/* SPDX-License-Identifier: GPL-3.0-only */
/* CS-1X's performances, the head of SOUNDS[] in cs1.c (program change 0 is the first): the layers (.xl) and the
 * performance settings (.pf) are in cs1x_perfs.h; the globals here as for every sound (a field left 0 takes the
 * default sound_load notes). */
#define XS(nm, c, x, l1, l2, p) .name = nm, .cat = c, .xl = x, .ln = {l1, l2}, .pf = &p, .tw = {TWEND}
    /* ---- trance */
    {XS("TRANCE GATE", C_PAD, XL_TGATE, "SAW A", "SAW B", PF_TGATE), .detune = 78, .unison = 30, .cho_mode = CHO_CHORUS, .cho_spd = 20,
     .cho_depth = 70, .rv_mix = 50, .rv_size = 100, .dly_time = 90, .dly_fb = 45, .dly_mix = 30, .dly_ping = 1, .dly_sync = 4, .vintage = 10},
    {XS("TRANCE ARP", C_LEAD, XL_TARP, "SAW PLUCK", "SAW DETUNE", PF_TARP), .detune = 74, .unison = 24, .rv_mix = 50, .rv_size = 100,
     .dly_time = 90, .dly_fb = 55, .dly_mix = 40, .dly_ping = 1, .dly_sync = 4, .vintage = 10},
    {XS("SUPER LEAD", C_LEAD, XL_SLEAD, "SAW 8'", "SAW 4'", PF_SLEAD), .detune = 74, .unison = 50, .porta = 18, .cho_mode = CHO_CHORUS,
     .cho_spd = 18, .cho_depth = 50, .rv_mix = 30, .dly_time = 90, .dly_fb = 50, .dly_mix = 35, .dly_ping = 1, .dly_sync = 4, .vintage = 10},
    {XS("HOOVER", C_LEAD, XL_HOOVER, "PWM 16'", "SAW 8'", PF_HOOVER), .detune = 80, .unison = 40, .porta = 34, .pbend = 100, .at_vco = 1,
     .cho_mode = CHO_CHORUS, .cho_spd = 30, .cho_depth = 100, .rv_mix = 40, .rv_size = 90},
    {XS("SQUARE LEAD", C_LEAD, XL_SQLEAD, "SQUARE", "PULSE 16'", PF_SQLEAD), .detune = 66, .porta = 14, .lfo_spd = 80, .rv_mix = 30,
     .dly_time = 80, .dly_fb = 40, .dly_mix = 25, .dly_sync = 3, .vintage = 10},
    /* ---- basses */
    {XS("ACID LINE", C_BASS, XL_ACID, "SAW 303", "PULSE 303", PF_ACID), .mix = 1, .drive = 30, .rv_mix = 10, .rv_size = 60,
     .dly_time = 60, .dly_fb = 35, .dly_mix = 20, .dly_sync = 1, .vintage = 1},
    {XS("SEQ BASS", C_BASS, XL_SEQB, "PULSE 16'", "SAW 8'", PF_SEQB), .detune = 68, .rv_mix = 10, .rv_size = 60, .vintage = 1},
    {XS("REESE BASS", C_BASS, XL_REESE, "SAW 16' A", "SAW 16' B", PF_REESE), .detune = 84, .drive = 40, .rv_mix = 10, .rv_size = 60, .vintage = 20},
    {XS("SUB BASS", C_BASS, XL_SUBB, "SINE SUB", "SAW 8'", PF_SUBB), .mix = 40, .rv_mix = 6, .rv_size = 50, .vintage = 1},
    {XS("FM BASS", C_BASS, XL_FMBASS, "FM 1:1", "SAW 16'", PF_FMBASS), .mix = 44, .rv_mix = 8, .rv_size = 50, .vintage = 1},
    /* ---- keys */
    {XS("DIGI PIANO", C_KEYS, XL_DPIANO, "FM TINE", "FM BELL", PF_DPIANO), .cho_mode = CHO_CHORUS, .cho_spd = 40, .cho_depth = 50,
     .rv_mix = 30, .rv_size = 80, .vintage = 1},
    {XS("HOUSE PIANO", C_KEYS, XL_HPIANO, "FM 1:2", "FM 1:1", PF_HPIANO), .detune = 66, .cho_mode = CHO_CHORUS, .cho_spd = 30, .cho_depth = 30,
     .rv_mix = 34, .rv_size = 80, .vintage = 1},
    {XS("DREAM PIANO", C_KEYS, XL_DPIANO2, "FM SOFT", "FM 1:3", PF_DPIANO2), .cho_mode = CHO_CHORUS, .cho_spd = 20, .cho_depth = 50,
     .rv_mix = 70, .rv_size = 120, .rv_shim = 30, .vintage = 1},
    {XS("HOUSE ORGAN", C_KEYS, XL_HORGAN, "FM ORGAN", "PERC 16'", PF_HORGAN), .cho_mode = CHO_CHORUS, .cho_spd = 60, .cho_depth = 40,
     .rv_mix = 20, .rv_size = 70, .vintage = 1},
    {XS("PLUCK ARP", C_KEYS, XL_PLUCK, "SAW PLUCK", "PULSE 4'", PF_PLUCK), .detune = 70, .rv_mix = 40, .rv_size = 90,
     .dly_time = 90, .dly_fb = 50, .dly_mix = 40, .dly_ping = 1, .dly_sync = 4, .vintage = 1},
    /* ---- brass and stabs */
    {XS("RAVE STAB", C_BRASS, XL_STAB, "SAW ROOT", "SAW FIFTH", PF_STAB), .detune = 70, .cho_mode = CHO_CHORUS, .cho_spd = 24, .cho_depth = 70,
     .rv_mix = 50, .rv_size = 90, .dly_time = 80, .dly_fb = 40, .dly_mix = 25, .dly_sync = 3, .vintage = 10},
    {XS("POWER BRASS", C_BRASS, XL_PBRASS, "SAW BRASS A", "SAW BRASS B", PF_PBRASS), .detune = 72, .cho_mode = CHO_CHORUS, .cho_spd = 22,
     .cho_depth = 60, .rv_mix = 36, .rv_size = 85, .vintage = 20},
    /* ---- pads and strings */
    {XS("WARM PAD", C_PAD, XL_WPAD, "SAW PAD", "PWM 16'", PF_WPAD), .detune = 72, .cho_mode = CHO_CHORUS, .cho_spd = 16, .cho_depth = 80,
     .rv_mix = 60, .rv_size = 115, .vintage = 40},
    {XS("SWEEP PAD", C_PAD, XL_SWEEP, "SAW+PULSE", "SAW 4'", PF_SWEEP), .detune = 70, .lfo_wave = LW_TRI, .lfo_spd = 30, .lfo_vcf = 90,
     .cho_mode = CHO_CHORUS, .cho_spd = 18, .cho_depth = 70, .ph_rate = 20, .ph_depth = 70, .ph_fb = 40, .ph_mix = 40, .rv_mix = 60, .rv_size = 110, .vintage = 30},
    {XS("BIG UNISON", C_PAD, XL_BIGU, "SAW 8'", "SAW 16'", PF_BIGU), .detune = 72, .unison = 60, .cho_mode = CHO_CHORUS, .cho_spd = 16,
     .cho_depth = 70, .rv_mix = 56, .rv_size = 110, .vintage = 30},
    {XS("DIGI WAVE", C_PAD, XL_DIGI, "FM 1:1.41", "FM 1:2.82", PF_DIGI), .detune = 68, .cho_mode = CHO_CHORUS, .cho_spd = 20, .cho_depth = 70,
     .rv_mix = 60, .rv_size = 110, .vintage = 10},
    {XS("STRINGS 90", C_STRINGS, XL_STR90, "PWM STRING", "SAW 4'", PF_STR90), .detune = 70, .cho_mode = CHO_CHORUS, .cho_spd = 20, .cho_depth = 90,
     .ph_rate = 24, .ph_depth = 60, .ph_fb = 30, .ph_mix = 50, .rv_mix = 50, .rv_size = 105, .vintage = 30},
    {XS("CHOIR AAH", C_PAD, XL_CHOIR, "VOX PULSE", "VOX SAW", PF_CHOIR), .detune = 68, .lfo_spd = 70, .lfo_vco = 14, .cho_mode = CHO_CHORUS,
     .cho_spd = 18, .cho_depth = 90, .rv_mix = 70, .rv_size = 118, .rv_shim = 20, .vintage = 30},
    /* ---- bells and effects */
    {XS("FM BELLS", C_BELLS, XL_FMBELL, "FM 1:3.5", "FM 1:1 4'", PF_FMBELL), .cho_mode = CHO_CHORUS, .cho_spd = 20, .cho_depth = 40,
     .rv_mix = 60, .rv_size = 110, .vintage = 1},
    {XS("GLASS ARP", C_BELLS, XL_GLASS, "FM 1:7", "FM 1:1 4'", PF_GLASS), .rv_mix = 50, .rv_size = 100, .dly_time = 80, .dly_fb = 55,
     .dly_mix = 40, .dly_ping = 1, .dly_sync = 2, .vintage = 1},
    {XS("NOISE RISER", C_FX, XL_RISER, "NOISE", "SAW 16'", PF_RISER), .rv_mix = 70, .rv_size = 115, .dly_time = 90, .dly_fb = 50,
     .dly_mix = 30, .dly_sync = 5, .vintage = 10},
#undef XS
