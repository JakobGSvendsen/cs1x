/* SPDX-License-Identifier: GPL-3.0-only */
/* CS-1X's own performances: the layers and the performance settings (scenes, ASSIGN targets, the arpeggiator).
 * The sounds' entries are in cs1x_sounds.h (the head of SOUNDS[] in cs1.c). Original recipes in the manner of the
 * 90s performance synths (trance, house, rave, the digital pianos and bells), on the CS-1 voice and its FM wave:
 * nothing here is read from any instrument's memory.
 *
 * A layer, in chan_patch_t's order:
 *   feet wave pw pwm pwm_spd noise sine vcf_lv level hp_cut hp_res lp_cut lp_res
 *   f_il f_al f_a f_d f_r v_a v_d v_s v_r it_brill it_level at_brill at_level
 * FM layers (W_FM): pw picks the ratio (pw / 8: 12 = 1, 28 = 2, 36 = 3, 44 = 3.5, 60 = 5, 76 = 7, 92 = 1.41,
 * 108 = 2.82, 124 = 14.1), pwm the index (127 = 2 pi), pwm_spd > 0 lets the PWM triangle wobble it. */

/* PERF(assign 1, assign 2, layers, arp on, pattern, octaves - 1, step, gate, swing, velocity, hold, bpm,
 *      scene 2's CUTOFF RESO ATTACK RELEASE ASSIGN1 ASSIGN2 BALANCE); scene 1 and the knobs at rest (64) */
#define PERF(a1, a2, lay, on, ty, oc, dv, gt, sw, vl, hd, bpm, c, r, at, rl, x1, x2, bl) \
    {{64, 64, 64, 64, 64, 64, 64}, {{64, 64, 64, 64, 64, 64, 64}, {c, r, at, rl, x1, x2, bl}}, {a1, a2}, lay, \
     on, ty, oc, dv, gt, sw, vl, hd, (bpm) - 40}

static const chan_patch_t XL_TGATE[2] = {
    {FT_8, W_SAW, 0, 0, 40, 0, 0, 120, 108, 0, 0, 92, 24, 64, 76, 0, 90, 60, 0, 60, 127, 58, 20, 40, 0, 0},
    {FT_8, W_SAW, 0, 0, 40, 0, 0, 120, 102, 0, 0, 96, 20, 64, 76, 0, 90, 60, 0, 60, 127, 58, 20, 40, 0, 0}};
static const perf_t PF_TGATE = PERF(AS_DELAY, AS_REVERB, 3, 1, ARP_CHORD, 0, ARD_16, 70, 0, 0, 1, 138, 100, 80, 64, 70, 80, 80, 64);

static const chan_patch_t XL_TARP[2] = {
    {FT_8, W_SAW, 0, 0, 40, 0, 0, 120, 112, 0, 0, 62, 52, 64, 100, 0, 80, 60, 0, 86, 0, 76, 40, 50, 0, 0},
    {FT_8, W_SAW, 0, 0, 40, 0, 0, 120, 100, 0, 0, 66, 40, 64, 96, 0, 80, 60, 0, 86, 0, 76, 40, 50, 0, 0}};
static const perf_t PF_TARP = PERF(AS_DELAY, AS_DECAY, 3, 1, ARP_UP, 2, ARD_16, 50, 0, 0, 1, 138, 96, 80, 64, 76, 80, 76, 64);

static const chan_patch_t XL_HOOVER[2] = {
    {FT_16, W_PULSE, 30, 120, 72, 0, 0, 120, 112, 20, 0, 100, 30, 64, 64, 0, 60, 60, 10, 60, 127, 70, 0, 30, 0, 0},
    {FT_8, W_SAW, 0, 0, 40, 0, 0, 120, 98, 0, 0, 104, 20, 64, 64, 0, 60, 60, 10, 60, 127, 70, 0, 30, 0, 0}};
static const perf_t PF_HOOVER = PERF(AS_PORTA, AS_DETUNE, 3, 0, ARP_UP, 0, ARD_16, 80, 0, 0, 0, 140, 84, 72, 64, 76, 96, 96, 64);

static const chan_patch_t XL_SLEAD[2] = {
    {FT_8, W_SAW, 0, 0, 40, 0, 0, 120, 110, 0, 0, 98, 30, 64, 84, 0, 80, 60, 4, 70, 120, 62, 30, 30, 0, 0},
    {FT_4, W_SAW, 0, 0, 40, 0, 0, 120, 66, 0, 0, 98, 30, 64, 84, 0, 80, 60, 4, 70, 120, 62, 30, 30, 0, 0}};
static const perf_t PF_SLEAD = PERF(AS_VIBRATO, AS_PORTA, 3, 0, ARP_UP, 0, ARD_16, 80, 0, 0, 0, 138, 90, 70, 64, 80, 90, 80, 64);

static const chan_patch_t XL_SQLEAD[2] = {
    {FT_8, W_PULSE, 0, 20, 60, 0, 0, 120, 112, 0, 0, 96, 40, 64, 80, 0, 80, 60, 6, 80, 120, 64, 20, 30, 0, 0},
    {FT_16, W_PULSE, 60, 0, 0, 0, 0, 120, 60, 0, 0, 96, 40, 64, 80, 0, 80, 60, 6, 80, 120, 64, 20, 30, 0, 0}};
static const perf_t PF_SQLEAD = PERF(AS_VIBRATO, AS_PORTA, 3, 0, ARP_UP, 0, ARD_16, 80, 0, 0, 0, 120, 84, 64, 64, 72, 100, 64, 80);

static const chan_patch_t XL_ACID[2] = {
    {FT_8, W_SAW, 0, 0, 40, 0, 0, 124, 118, 0, 0, 34, 112, 64, 112, 0, 72, 40, 0, 70, 127, 46, 40, 50, 0, 0},
    {FT_8, W_PULSE, 0, 0, 40, 0, 0, 124, 118, 0, 0, 34, 112, 64, 112, 0, 72, 40, 0, 70, 127, 46, 40, 50, 0, 0}};
static const perf_t PF_ACID = PERF(AS_FENV, AS_DECAY, 1, 1, ARP_UP, 0, ARD_16, 55, 20, 0, 1, 130, 104, 80, 64, 64, 80, 80, 64);

static const chan_patch_t XL_SEQB[2] = {
    {FT_16, W_PULSE, 40, 0, 0, 0, 0, 127, 127, 0, 0, 60, 60, 64, 96, 0, 70, 50, 0, 74, 60, 46, 40, 50, 0, 0},
    {FT_8, W_SAW, 0, 0, 40, 0, 0, 120, 80, 0, 0, 60, 60, 64, 96, 0, 70, 50, 0, 74, 60, 46, 40, 50, 0, 0}};
static const perf_t PF_SEQB = PERF(AS_FENV, AS_DECAY, 3, 1, ARP_ORDER, 0, ARD_16, 45, 0, 0, 1, 125, 92, 76, 64, 64, 80, 84, 64);

static const chan_patch_t XL_REESE[2] = {
    {FT_16, W_SAW, 0, 0, 40, 0, 0, 120, 110, 0, 0, 66, 30, 64, 64, 0, 60, 50, 0, 70, 127, 48, 0, 30, 0, 0},
    {FT_16, W_SAW, 0, 0, 40, 0, 0, 120, 110, 0, 0, 66, 30, 64, 64, 0, 60, 50, 0, 70, 127, 48, 0, 30, 0, 0}};
static const perf_t PF_REESE = PERF(AS_DETUNE, AS_DRIVE, 3, 0, ARP_UP, 0, ARD_16, 80, 0, 0, 0, 170, 90, 80, 64, 64, 90, 90, 64);

static const chan_patch_t XL_SUBB[2] = {
    {FT_16, W_SAW, 0, 0, 40, 0, 120, 40, 120, 0, 0, 50, 10, 64, 80, 0, 70, 40, 0, 70, 127, 40, 0, 40, 0, 0},
    {FT_8, W_SAW, 0, 0, 40, 0, 0, 120, 60, 0, 0, 50, 10, 64, 80, 0, 70, 40, 0, 70, 127, 40, 0, 40, 0, 0}};
static const perf_t PF_SUBB = PERF(AS_FENV, AS_DRIVE, 3, 0, ARP_UP, 0, ARD_16, 80, 0, 0, 0, 120, 80, 64, 64, 64, 90, 90, 80);

static const chan_patch_t XL_FMBASS[2] = {
    {FT_16, W_FM, 12, 80, 0, 0, 0, 120, 120, 0, 0, 70, 40, 64, 100, 0, 80, 50, 0, 90, 60, 46, 30, 50, 0, 0},
    {FT_16, W_SAW, 0, 0, 40, 0, 0, 120, 100, 0, 0, 60, 40, 64, 100, 0, 80, 50, 0, 90, 60, 46, 30, 50, 0, 0}};
static const perf_t PF_FMBASS = PERF(AS_FMIDX, AS_DECAY, 3, 0, ARP_UP, 0, ARD_16, 80, 0, 0, 0, 120, 90, 64, 64, 64, 96, 80, 64);

static const chan_patch_t XL_DPIANO[2] = {
    {FT_8, W_FM, 12, 40, 0, 0, 0, 127, 127, 0, 0, 100, 0, 64, 96, 0, 96, 60, 0, 100, 10, 80, 50, 70, 0, 0},
    {FT_8, W_FM, 124, 20, 0, 0, 0, 120, 80, 0, 0, 127, 0, 64, 64, 0, 60, 60, 0, 80, 0, 70, 0, 70, 0, 0}};
static const perf_t PF_DPIANO = PERF(AS_FMIDX, AS_CHORUS, 3, 0, ARP_UP, 0, ARD_16, 80, 0, 0, 0, 120, 84, 64, 64, 80, 90, 96, 64);

static const chan_patch_t XL_HPIANO[2] = {
    {FT_8, W_FM, 28, 50, 0, 0, 0, 127, 127, 10, 0, 104, 10, 64, 92, 0, 90, 60, 0, 98, 8, 78, 60, 70, 0, 0},
    {FT_8, W_FM, 12, 60, 0, 0, 0, 127, 112, 10, 0, 104, 10, 64, 92, 0, 90, 60, 0, 96, 8, 78, 60, 70, 0, 0}};
static const perf_t PF_HPIANO = PERF(AS_FMIDX, AS_REVERB, 3, 0, ARP_UP, 0, ARD_16, 80, 0, 0, 0, 122, 80, 64, 64, 72, 90, 84, 64);

static const chan_patch_t XL_DPIANO2[2] = {
    {FT_8, W_FM, 12, 30, 0, 0, 0, 127, 127, 0, 0, 104, 0, 64, 84, 0, 100, 90, 0, 104, 0, 104, 40, 70, 0, 0},
    {FT_4, W_FM, 36, 30, 0, 0, 0, 120, 70, 0, 0, 100, 0, 64, 84, 0, 100, 90, 0, 100, 0, 100, 40, 80, 0, 0}};
static const perf_t PF_DPIANO2 = PERF(AS_REVERB, AS_FMIDX, 3, 0, ARP_UP, 0, ARD_16, 80, 0, 0, 0, 100, 76, 64, 64, 90, 96, 84, 64);

static const chan_patch_t XL_HORGAN[2] = {
    {FT_8, W_FM, 28, 24, 0, 0, 0, 127, 127, 0, 0, 110, 0, 64, 64, 0, 60, 60, 0, 72, 80, 44, 0, 0, 0, 0},
    {FT_16, W_PULSE, 0, 0, 0, 0, 0, 120, 110, 0, 0, 84, 0, 64, 90, 0, 70, 50, 0, 70, 40, 44, 0, 0, 0, 0}};
static const perf_t PF_HORGAN = PERF(AS_FMIDX, AS_DECAY, 3, 0, ARP_UP, 0, ARD_16, 80, 0, 0, 0, 124, 84, 64, 64, 64, 96, 90, 64);

static const chan_patch_t XL_STAB[2] = {
    {FT_8, W_SAW, 0, 0, 40, 0, 0, 127, 127, 0, 0, 90, 40, 64, 100, 0, 82, 60, 0, 92, 30, 70, 40, 40, 0, 0},
    {FT_53, W_SAW, 0, 0, 40, 0, 0, 127, 112, 0, 0, 94, 40, 64, 100, 0, 82, 60, 0, 92, 30, 70, 40, 40, 0, 0}};
static const perf_t PF_STAB = PERF(AS_DELAY, AS_REVERB, 3, 0, ARP_UP, 0, ARD_16, 80, 0, 0, 0, 132, 96, 80, 64, 72, 90, 90, 64);

static const chan_patch_t XL_PBRASS[2] = {
    {FT_8, W_SAW, 0, 0, 40, 0, 0, 120, 112, 0, 0, 70, 30, 54, 96, 40, 84, 60, 30, 90, 110, 64, 30, 40, 0, 0},
    {FT_8, W_SAW, 0, 0, 40, 0, 0, 120, 104, 0, 0, 74, 30, 54, 96, 44, 84, 60, 32, 90, 110, 64, 30, 40, 0, 0}};
static const perf_t PF_PBRASS = PERF(AS_FENV, AS_DECAY, 3, 0, ARP_UP, 0, ARD_16, 80, 0, 0, 0, 120, 90, 70, 52, 72, 84, 80, 64);

static const chan_patch_t XL_WPAD[2] = {
    {FT_8, W_SAW, 0, 0, 40, 0, 0, 120, 106, 0, 0, 74, 30, 64, 74, 96, 110, 100, 92, 100, 127, 100, 0, 20, 0, 0},
    {FT_16, W_PULSE, 20, 90, 40, 0, 0, 120, 98, 0, 0, 70, 20, 64, 70, 100, 110, 100, 96, 100, 127, 104, 0, 20, 0, 0}};
static const perf_t PF_WPAD = PERF(AS_PWM, AS_LFOVCF, 3, 0, ARP_UP, 0, ARD_16, 80, 0, 0, 0, 120, 100, 76, 40, 72, 90, 90, 64);

static const chan_patch_t XL_SWEEP[2] = {
    {FT_8, W_BOTH, 30, 60, 30, 0, 0, 120, 106, 0, 0, 60, 70, 64, 64, 0, 60, 100, 90, 100, 127, 104, 0, 0, 0, 0},
    {FT_4, W_SAW, 0, 0, 40, 0, 0, 120, 78, 10, 0, 64, 60, 64, 64, 0, 60, 100, 90, 100, 127, 104, 0, 0, 0, 0}};
static const perf_t PF_SWEEP = PERF(AS_LFOSPD, AS_PHASER, 3, 0, ARP_UP, 0, ARD_16, 80, 0, 0, 0, 120, 90, 80, 64, 72, 90, 100, 64);

static const chan_patch_t XL_STR90[2] = {
    {FT_8, W_PULSE, 10, 70, 50, 0, 0, 120, 110, 30, 0, 96, 10, 64, 64, 0, 60, 90, 84, 100, 127, 96, 10, 20, 0, 0},
    {FT_4, W_SAW, 0, 0, 40, 0, 0, 120, 78, 30, 0, 92, 10, 64, 64, 0, 60, 90, 84, 100, 127, 96, 10, 20, 0, 0}};
static const perf_t PF_STR90 = PERF(AS_PHASER, AS_DETUNE, 3, 0, ARP_UP, 0, ARD_16, 80, 0, 0, 0, 120, 84, 64, 40, 80, 100, 90, 64);

static const chan_patch_t XL_CHOIR[2] = {
    {FT_8, W_PULSE, 50, 40, 30, 4, 30, 110, 108, 60, 40, 70, 60, 64, 64, 0, 60, 90, 88, 100, 127, 96, 0, 20, 0, 0},
    {FT_8, W_SAW, 0, 0, 40, 0, 40, 100, 90, 70, 50, 80, 70, 64, 64, 0, 60, 90, 88, 100, 127, 96, 0, 20, 0, 0}};
static const perf_t PF_CHOIR = PERF(AS_VIBRATO, AS_REVERB, 3, 0, ARP_UP, 0, ARD_16, 80, 0, 0, 0, 120, 80, 72, 56, 76, 84, 90, 64);

static const chan_patch_t XL_DIGI[2] = {
    {FT_8, W_FM, 92, 60, 30, 0, 0, 120, 104, 0, 0, 110, 20, 64, 64, 0, 60, 90, 70, 100, 127, 96, 0, 20, 0, 0},
    {FT_8, W_FM, 108, 40, 24, 0, 0, 120, 88, 0, 0, 110, 20, 64, 64, 0, 60, 90, 74, 100, 127, 96, 0, 20, 0, 0}};
static const perf_t PF_DIGI = PERF(AS_FMIDX, AS_CHORUS, 3, 0, ARP_UP, 0, ARD_16, 80, 0, 0, 0, 120, 72, 64, 64, 76, 100, 90, 64);

static const chan_patch_t XL_BIGU[2] = {
    {FT_8, W_SAW, 0, 0, 40, 0, 0, 120, 100, 0, 0, 84, 24, 64, 70, 90, 100, 100, 80, 100, 127, 100, 0, 20, 0, 0},
    {FT_16, W_SAW, 0, 0, 40, 0, 0, 120, 92, 0, 0, 80, 24, 64, 70, 90, 100, 100, 84, 100, 127, 100, 0, 20, 0, 0}};
static const perf_t PF_BIGU = PERF(AS_DETUNE, AS_REVERB, 3, 0, ARP_UP, 0, ARD_16, 80, 0, 0, 0, 120, 96, 72, 50, 72, 90, 90, 64);

static const chan_patch_t XL_PLUCK[2] = {
    {FT_8, W_SAW, 0, 0, 40, 0, 0, 127, 127, 0, 0, 56, 60, 64, 104, 0, 76, 60, 0, 88, 0, 80, 50, 50, 0, 0},
    {FT_4, W_PULSE, 30, 0, 0, 0, 0, 120, 70, 0, 0, 56, 60, 64, 104, 0, 76, 60, 0, 88, 0, 80, 50, 60, 0, 0}};
static const perf_t PF_PLUCK = PERF(AS_DELAY, AS_DECAY, 3, 1, ARP_UPDN, 1, ARD_16, 60, 0, 0, 1, 128, 92, 72, 64, 72, 90, 84, 64);

static const chan_patch_t XL_FMBELL[2] = {
    {FT_8, W_FM, 44, 70, 0, 0, 0, 127, 127, 0, 0, 127, 0, 64, 64, 0, 60, 60, 0, 108, 0, 100, 40, 50, 0, 0},
    {FT_4, W_FM, 12, 30, 0, 0, 0, 120, 70, 0, 0, 127, 0, 64, 64, 0, 60, 60, 0, 112, 0, 104, 40, 60, 0, 0}};
static const perf_t PF_FMBELL = PERF(AS_FMIDX, AS_REVERB, 3, 0, ARP_UP, 0, ARD_16, 80, 0, 0, 0, 120, 64, 64, 64, 84, 100, 90, 64);

static const chan_patch_t XL_GLASS[2] = {
    {FT_8, W_FM, 76, 50, 0, 0, 0, 120, 108, 0, 0, 127, 0, 64, 64, 0, 60, 60, 0, 96, 0, 90, 40, 60, 0, 0},
    {FT_4, W_FM, 12, 20, 0, 0, 0, 120, 76, 0, 0, 127, 0, 64, 64, 0, 60, 60, 0, 96, 0, 90, 40, 60, 0, 0}};
static const perf_t PF_GLASS = PERF(AS_FMIDX, AS_DELAY, 3, 1, ARP_UP, 2, ARD_16T, 70, 0, 0, 1, 120, 64, 64, 64, 84, 96, 90, 64);

static const chan_patch_t XL_RISER[2] = {
    {FT_8, W_SAW, 0, 0, 40, 110, 0, 120, 100, 20, 40, 30, 80, 64, 127, 124, 127, 100, 110, 100, 127, 104, 0, 0, 0, 0},
    {FT_16, W_SAW, 0, 0, 40, 0, 0, 120, 60, 20, 40, 30, 80, 64, 127, 124, 127, 100, 110, 100, 127, 104, 0, 0, 0, 0}};
static const perf_t PF_RISER = PERF(AS_NOISE, AS_REVERB, 3, 0, ARP_UP, 0, ARD_16, 80, 0, 0, 0, 120, 96, 90, 40, 72, 90, 90, 64);
