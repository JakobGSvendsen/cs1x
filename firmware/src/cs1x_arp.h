/* SPDX-License-Identifier: GPL-3.0-only */
/* CS-1X's arpeggiator: the held notes played one at a time in a pattern, over 1 to 4 octaves, at a step of the
 * tempo, the way the 90s dance and trance performances used one.
 *
 *   patterns   UP, DOWN, UP/DN and DN/UP (the ends not played twice), RANDOM, ORDER (as played), CHORD (all at once)
 *   step       1/4 .. 1/32 with the triplets; GATE the share of the step a note holds (127: legato); SWING delays
 *              every second step by up to a third of it; VELOC 0 plays the notes as they were played, else fixed
 *   clock      MIDI clock when it runs (start restarts the pattern), else the performance's own TEMPO
 *   HOLD       the notes stay after the keys let go; the next key after all were up starts a new chord
 *
 * The main loop's (it also plays the notes the keys and MIDI bring): voice_on / voice_off as a key would. A step
 * sounds at the next audio block after the main loop starts it, as every note does: 5.8 ms at most. */
#define ARP_MAX 16u
static uint8_t arp_held[ARP_MAX], arp_hvel[ARP_MAX], arp_n;   /* the notes held (or latched), as played */
static uint8_t arp_phys;                         /* keys physically down (HOLD: 0 means the next starts a new chord) */
static uint8_t arp_down[128 / 8];                /* which notes are physically down (the pedal's release keeps those) */
static uint8_t arp_sounding[ARP_MAX], arp_ns;    /* the notes the arpeggiator has on now */
static uint32_t arp_step;                        /* steps played since the pattern started */
static uint32_t arp_clk;                         /* clock pulses since the grid's start (MIDI start, or the first note
                                                  * on the own tempo): a step on every multiple of the step's pulses */
static uint32_t arp_off_ms, arp_due_ms;          /* when the step's notes end; a swung step's start */
static uint8_t arp_due;                          /* a swung step waits for arp_due_ms */
static uint32_t arp_acc_q10, arp_last_ms;        /* the internal clock: ms in 1/1024 since the last pulse */
static uint32_t arp_rng = 0x2545F491u;
static uint8_t arp_ext;                          /* stepping from MIDI clock (not the internal tempo) */
static uint8_t arp_kick;                         /* own tempo: a pulse now (the first note of a chord) */

static void arp_notes_off(void)
{
    uint32_t i;
    for (i = 0; i < arp_ns; i++) { voice_off(arp_sounding[i]); midi_send(0x80, arp_sounding[i], 0); }
    arp_ns = 0;
}
static void arp_reset(void) { arp_step = 0; arp_due = 0; }
static void arp_clear(void)
{
    uint32_t i;
    arp_notes_off(); arp_n = 0; arp_reset();
    arp_phys = 0;
    for (i = 0; i < sizeof arp_down; i++) arp_down[i] = 0;
}

/* a key down or up while the arpeggiator is on */
static void arp_key(uint32_t note, uint32_t vel, int on, int sustained)
{
    uint32_t i, j;
    if (on) {
        if (!arp_phys && (perf.arp_hold || sustained)) arp_n = 0;   /* HOLD: a new chord after all keys were up */
        if (!(arp_down[note >> 3] >> (note & 7u) & 1u) && arp_phys < 255u) arp_phys++;
        arp_down[note >> 3] |= (uint8_t)(1u << (note & 7u));
        for (i = 0; i < arp_n; i++) if (arp_held[i] == note) { arp_hvel[i] = (uint8_t)vel; return; }
        if (!arp_n) {                                    /* the first note: the pattern from its start */
            arp_reset();
            if (!arp_ext) { arp_clk = 0; arp_acc_q10 = 0; arp_kick = 1; }   /* own tempo: the grid starts now, the note at once */
        }
        if (arp_n == ARP_MAX) {                          /* full: the oldest goes */
            for (i = 1; i < ARP_MAX; i++) { arp_held[i - 1] = arp_held[i]; arp_hvel[i - 1] = arp_hvel[i]; }
            arp_n--;
        }
        arp_held[arp_n] = (uint8_t)note; arp_hvel[arp_n] = (uint8_t)vel; arp_n++;
        return;
    }
    if (arp_down[note >> 3] >> (note & 7u) & 1u) { arp_down[note >> 3] &= (uint8_t)~(1u << (note & 7u)); if (arp_phys) arp_phys--; }
    if (perf.arp_hold || sustained) return;               /* latched */
    for (i = 0; i < arp_n; i++)
        if (arp_held[i] == note) {
            for (j = i + 1u; j < arp_n; j++) { arp_held[j - 1u] = arp_held[j]; arp_hvel[j - 1u] = arp_hvel[j]; }
            arp_n--;
            break;
        }
    if (!arp_n) arp_notes_off();
}
/* the pedal let go: the notes no key holds go (unless HOLD) */
static void arp_release_unheld(void)
{
    uint32_t i, j = 0;
    if (perf.arp_hold) return;
    for (i = 0; i < arp_n; i++)                          /* keep the notes still down */
        if (arp_down[arp_held[i] >> 3] >> (arp_held[i] & 7u) & 1u) { arp_held[j] = arp_held[i]; arp_hvel[j] = arp_hvel[i]; j++; }
    arp_n = (uint8_t)j;
    if (!arp_n) arp_notes_off();
}

static uint32_t arp_step_ms(void)                 /* the step's length in ms, from the tempo in use */
{
    uint32_t q = arp_ext ? beat_ms : 60000u / (40u + perf.arp_bpm);
    return q * ARD_PULSES[perf.arp_div % NARD] / 24u;
}
/* the note of step s of the pattern: the held notes sorted (or as played) across the octaves */
static uint32_t arp_pick(uint32_t s, uint8_t *vel)
{
    uint8_t srt[ARP_MAX], sv[ARP_MAX];
    uint32_t i, j, n = arp_n, oct = perf.arp_oct + 1u, len = n * oct, idx, note;
    for (i = 0; i < n; i++) { srt[i] = arp_held[i]; sv[i] = arp_hvel[i]; }
    if (perf.arp_type != ARP_ORDER)                   /* an insertion sort: 16 at most */
        for (i = 1; i < n; i++)
            for (j = i; j && srt[j - 1u] > srt[j]; j--) {
                uint8_t t = srt[j]; srt[j] = srt[j - 1u]; srt[j - 1u] = t;
                t = sv[j]; sv[j] = sv[j - 1u]; sv[j - 1u] = t;
            }
    switch (perf.arp_type) {
    case ARP_DOWN: idx = len - 1u - s % len; break;
    case ARP_UPDN: case ARP_DNUP: {                   /* there and back, the top and bottom once */
        uint32_t per = len > 1u ? 2u * len - 2u : 1u, p = s % per;
        idx = p < len ? p : per - p;
        if (perf.arp_type == ARP_DNUP) idx = len - 1u - idx;
        break;
    }
    case ARP_RANDOM: idx = (noise32(&arp_rng) >> 8) % len; break;
    default: idx = s % len; break;                    /* UP, ORDER */
    }
    note = srt[idx % n] + 12u * (idx / n);
    *vel = perf.arp_vel ? perf.arp_vel : sv[idx % n];
    return note > 127u ? srt[idx % n] : note;       /* (past the top: the octave the key played) */
}
static void arp_fire(void)                        /* a step: the last one's notes end, this one's start */
{
    uint32_t gate = perf.arp_gate, len = arp_step_ms();
    arp_notes_off();
    if (!arp_n) return;
    if (perf.arp_type == ARP_CHORD) {
        uint32_t i, o = arp_step % (perf.arp_oct + 1u);
        for (i = 0; i < arp_n && arp_ns < ARP_MAX; i++) {
            uint32_t nt = arp_held[i] + 12u * o, v = perf.arp_vel ? perf.arp_vel : arp_hvel[i];
            if (nt > 127u) continue;
            voice_on(nt, v); midi_send(0x90, nt, v); arp_sounding[arp_ns++] = (uint8_t)nt;
        }
    } else {
        uint8_t v;
        uint32_t nt = arp_pick(arp_step, &v);
        voice_on(nt, v); midi_send(0x90, nt, v); arp_sounding[arp_ns++] = (uint8_t)nt;
    }
    arp_step++;
    arp_off_ms = fm1_ms + (gate >= 127u ? len + 1000u : (len * (gate + 1u)) >> 7);   /* legato: until the next step */
    if (arp_off_ms == fm1_ms) arp_off_ms++;
}
/* a clock pulse (24 a quarter note), from MIDI or the internal tempo */
static void arp_pulse(void)
{
    uint32_t on_grid = arp_clk % ARD_PULSES[perf.arp_div % NARD] == 0u;
    arp_clk++;
    if (!perf.arp_on || !arp_n || !on_grid) return;
    if (perf.arp_swing && (arp_step & 1u)) {          /* every second step later, by up to a third of a step */
        arp_due = 1;
        arp_due_ms = fm1_ms + arp_step_ms() * perf.arp_swing / 381u;
        return;
    }
    arp_fire();
}
static void arp_midi_clock(void) { arp_ext = 1; arp_pulse(); }
static void arp_midi_start(void) { arp_reset(); arp_clk = 0; arp_ext = 1; }   /* the next pulse is the bar's first: the pattern's first step */
/* once a main loop pass: the internal clock when MIDI clock is not running, swung steps, the gates */
static void arp_poll(int clock_running)
{
    uint32_t now = fm1_ms, dt = now - arp_last_ms;
    arp_last_ms = now;
    if (arp_ext && !clock_running) arp_ext = 0;       /* the clock stopped: the own tempo again */
    if (!perf.arp_on) { if (arp_ns) arp_notes_off(); return; }
    if (arp_due && (int32_t)(now - arp_due_ms) >= 0) { arp_due = 0; arp_fire(); }
    if (arp_ns && (int32_t)(now - arp_off_ms) >= 0) arp_notes_off();
    if (!arp_ext) {
        uint32_t period_q10 = 2560000u / (40u + perf.arp_bpm);   /* a pulse: 60000 / bpm / 24 ms, in 1/1024 ms */
        if (dt > 100u) dt = 100u;                     /* (a long pass, a flash save: no burst of steps after it) */
        arp_acc_q10 += dt << 10;
        if (arp_kick) { arp_kick = 0; arp_pulse(); }   /* (the grid's first pulse: the note at once) */
        while (arp_acc_q10 >= period_q10) { arp_acc_q10 -= period_q10; arp_pulse(); }
    }
}
