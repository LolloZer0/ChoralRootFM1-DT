/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 CoralFlower contributors (FicusFicusov, <https://github.com/FicusFicusov/CoralFlower>)
 * Modifications Copyright (C) 2026 ChoralRoot FM-1 contributors (a fork of Felucca) */
/* The drums' kits (cr_drum.c): SLOOP's 808, 909, Afro, Ambient and Tribal synth kits translated to ChoralRoot's
 * existing voices, with the original ChoralRoot Lo-Fi kit retained in slot 2. Each kit uses the five sounds
 * ChoralRoot's drums play (kick, snare, clap, closed and open hat).
 *
 * A row: wave, noise, filter, teeth, route, pitch (p16), metal pitch (p16), ratio (Q12), then BEND BTAU ODEC O2 OLEV
 * CUT RES NDEC NLEV FM GAP CLICK DRIVE LEVEL (0..127; LEVEL 0.5 dB a step, 96 as is). Times (BTAU ODEC NDEC): 0.3 ms x
 * 2^(v / 10), so 40 is 4.8 ms, 60 19 ms, 80 77 ms, 90 154 ms, 100 307 ms, 110 614 ms. CUT: 60 is 0.6 kHz, 70 1 kHz,
 * 80 1.6 kHz, 90 2.6 kHz, 100 4.3 kHz, 110 7.1 kHz, 120 11.6 kHz. B is the harder hit: more bend, click, noise and
 * drive, 2 dB louder. The last six numbers: the kit's MORPH (each drum's Character at rest), VARY, RATE, BITS, ROOM,
 * RTAU. The table lives in a resource region (CRD_RES, choralroot.c): the FM-1's second (.res2.drum, cr_res.h CR_RES2),
 * the SMK-37's own (.res.drum); cr_drum.c crd_kit_load copies a kit into RAM, never from a region that is not there.
 * 266 B a kit (CoralFlower's nine sounds: 514) */

#define DS(w, n, f, t, r, p, mp, ra, bend, btau, odec, o2, olev, cut, res, ndec, nlev, fm, gap, click, drive, level) \
    {w, n, f, t, r, p, mp, ra, bend, btau, odec, o2, olev, cut, res, ndec, nlev, fm, gap, click, drive, level}

#ifndef CRD_RES
#define CRD_RES          /* (choralroot.c: the resource region's section on the FM-1) */
#endif

static const char *const CRD_KIT_NAME[] = {"808", "909", "Lo-Fi", "Afro", "Ambient", "Tribal"};
static const crd_kit_t CRD_KITS[] CRD_RES = {
    {   /* 808: SLOOP's sub kick, two-tone snare and metallic hats */
     {
        DS(DSW_SINE, DSN_NONE, DSF_LP, 0, 0, 502, 0, 0, 72, 68, 114, 0, 124, 127, 0, 74, 0, 0, 0, 15, 36, 91),
        DS(DSW_ADD, DSN_WHITE, DSF_HP, 0, 0, 864, 0, 7296, 12, 56, 86, 122, 96, 82, 16, 91, 100, 0, 0, 22, 0, 94),
        DS(DSW_SINE, DSN_WHITE, DSF_BP, 4, 0, 694, 0, 0, 0, 60, 84, 0, 0, 74, 49, 96, 122, 0, 81, 0, 0, 120),
        DS(DSW_SINE, DSN_METAL, DSF_BP, 0, 0, 892, 892, 0, 0, 60, 84, 0, 0, 116, 53, 71, 118, 0, 0, 10, 0, 90),
        DS(DSW_SINE, DSN_METAL, DSF_BP, 0, 0, 892, 892, 0, 0, 60, 84, 0, 0, 115, 49, 104, 114, 0, 0, 0, 0, 124),
     },
     {
        DS(DSW_SINE, DSN_NONE, DSF_LP, 0, 0, 502, 0, 0, 80, 68, 114, 0, 124, 127, 0, 74, 12, 0, 0, 35, 48, 95),
        DS(DSW_ADD, DSN_WHITE, DSF_HP, 0, 0, 864, 0, 7296, 20, 56, 86, 122, 96, 102, 16, 91, 112, 0, 0, 42, 12, 98),
        DS(DSW_SINE, DSN_WHITE, DSF_BP, 4, 0, 694, 0, 0, 8, 60, 84, 0, 0, 94, 49, 96, 127, 0, 81, 20, 12, 124),
        DS(DSW_SINE, DSN_METAL, DSF_BP, 0, 0, 892, 892, 0, 8, 60, 84, 0, 0, 127, 53, 71, 127, 0, 0, 30, 12, 94),
        DS(DSW_SINE, DSN_METAL, DSF_BP, 0, 0, 892, 892, 0, 8, 60, 84, 0, 0, 127, 49, 104, 126, 0, 0, 20, 12, 127),
     },
     16, 20, 1, 0, 0, 0},
    {   /* 909: SLOOP's punchy kick, driven snare and cymbal hats */
     {
        DS(DSW_SINE, DSN_WHITE, DSF_LP, 0, 0, 512, 0, 0, 120, 68, 102, 0, 124, 103, 12, 43, 40, 0, 0, 38, 36, 101),
        DS(DSW_ADD, DSN_WHITE, DSF_HP, 0, 0, 871, 0, 6528, 28, 57, 85, 97, 92, 71, 12, 95, 116, 0, 0, 30, 22, 100),
        DS(DSW_SINE, DSN_WHITE, DSF_BP, 4, 0, 694, 0, 0, 0, 60, 84, 0, 0, 76, 53, 99, 124, 0, 81, 0, 0, 118),
        DS(DSW_SINE, DSN_METAL, DSF_HP, 0, 0, 924, 924, 0, 0, 60, 84, 0, 0, 113, 33, 76, 114, 0, 8, 12, 0, 119),
        DS(DSW_SINE, DSN_METAL, DSF_HP, 0, 0, 924, 924, 0, 0, 60, 84, 0, 0, 112, 33, 107, 110, 0, 8, 0, 0, 106),
     },
     {
        DS(DSW_SINE, DSN_WHITE, DSF_LP, 0, 0, 512, 0, 0, 127, 68, 102, 0, 124, 123, 12, 43, 52, 0, 0, 58, 48, 105),
        DS(DSW_ADD, DSN_WHITE, DSF_HP, 0, 0, 871, 0, 6528, 36, 57, 85, 97, 92, 91, 12, 95, 127, 0, 0, 50, 34, 104),
        DS(DSW_SINE, DSN_WHITE, DSF_BP, 4, 0, 694, 0, 0, 8, 60, 84, 0, 0, 96, 53, 99, 127, 0, 81, 20, 12, 122),
        DS(DSW_SINE, DSN_METAL, DSF_HP, 0, 0, 924, 924, 0, 8, 60, 84, 0, 0, 127, 33, 76, 126, 0, 8, 32, 12, 123),
        DS(DSW_SINE, DSN_METAL, DSF_HP, 0, 0, 924, 924, 0, 8, 60, 84, 0, 0, 127, 33, 107, 122, 0, 8, 20, 12, 110),
     },
     16, 24, 1, 0, 0, 0},
    {   /* Lo-Fi: lo-fi: dusty and dull, short, soft cymbals, an old sampler's grit */
     {
        DS(DSW_ADD, DSN_WHITE, DSF_LP, 0, 0, 552, 0, 12288, 30, 55, 80, 35, 127, 70, 0, 40, 15, 0, 0, 0, 70, 102),
        DS(DSW_ADD, DSN_WHITE, DSF_LP, 0, 0, 912, 0, 6554, 6, 50, 72, 70, 115, 93, 20, 74, 100, 0, 0, 0, 50, 96),
        DS(DSW_SINE, DSN_WHITE, DSF_BP, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 68, 30, 74, 110, 0, 55, 0, 40, 112),
        DS(DSW_SINE, DSN_RING, DSF_BP, 0, 0, 0, 1270, 0, 0, 0, 0, 0, 0, 102, 20, 55, 110, 0, 16, 15, 30, 94),
        DS(DSW_SINE, DSN_RING, DSF_BP, 0, 0, 0, 1270, 0, 0, 0, 0, 0, 0, 100, 20, 80, 105, 0, 16, 0, 30, 90),
     },
     {
        DS(DSW_ADD, DSN_WHITE, DSF_LP, 0, 0, 552, 0, 12288, 40, 57, 82, 35, 127, 70, 0, 40, 25, 0, 0, 0, 82, 106),
        DS(DSW_ADD, DSN_WHITE, DSF_LP, 0, 0, 912, 0, 6554, 10, 50, 74, 80, 123, 96, 20, 77, 112, 0, 0, 0, 60, 100),
        DS(DSW_SINE, DSN_WHITE, DSF_BP, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 70, 30, 77, 120, 0, 53, 0, 50, 116),
        DS(DSW_SINE, DSN_RING, DSF_BP, 0, 0, 0, 1270, 0, 0, 0, 0, 0, 0, 104, 20, 58, 123, 0, 16, 30, 30, 98),
        DS(DSW_SINE, DSN_RING, DSF_BP, 0, 0, 0, 1270, 0, 0, 0, 0, 0, 0, 102, 20, 83, 117, 0, 16, 0, 30, 94),
     },
     40, 50, 3, 8, 0, 0},
    {   /* Afro: SLOOP's round kick, bright snare and inherited 808 hats */
     {
        DS(DSW_SINE, DSN_NONE, DSF_LP, 0, 0, 552, 0, 0, 72, 68, 98, 0, 120, 85, 12, 74, 0, 0, 0, 12, 36, 102),
        DS(DSW_ADD, DSN_WHITE, DSF_BP, 0, 0, 1024, 0, 6144, 12, 50, 76, 69, 92, 103, 37, 76, 70, 0, 0, 30, 0, 106),
        DS(DSW_SINE, DSN_WHITE, DSF_BP, 4, 0, 694, 0, 0, 0, 60, 84, 0, 0, 74, 49, 96, 122, 0, 81, 0, 0, 116),
        DS(DSW_SINE, DSN_METAL, DSF_BP, 0, 0, 760, 760, 0, 0, 60, 84, 0, 0, 96, 34, 62, 100, 0, 0, 5, 0, 88),
        DS(DSW_SINE, DSN_METAL, DSF_BP, 0, 0, 760, 760, 0, 0, 60, 84, 0, 0, 112, 40, 78, 112, 0, 0, 18, 8, 94),
     },
     {
        DS(DSW_SINE, DSN_NONE, DSF_LP, 0, 0, 552, 0, 0, 80, 68, 98, 0, 120, 105, 12, 74, 12, 0, 0, 32, 48, 106),
        DS(DSW_ADD, DSN_WHITE, DSF_BP, 0, 0, 1024, 0, 6144, 20, 50, 76, 69, 92, 123, 37, 76, 82, 0, 0, 50, 12, 110),
        DS(DSW_SINE, DSN_WHITE, DSF_BP, 4, 0, 694, 0, 0, 8, 60, 84, 0, 0, 94, 49, 96, 127, 0, 81, 20, 12, 120),
        DS(DSW_SINE, DSN_METAL, DSF_BP, 0, 0, 760, 760, 0, 8, 60, 84, 0, 0, 108, 34, 62, 112, 0, 0, 22, 12, 92),
        DS(DSW_SINE, DSN_METAL, DSF_BP, 0, 0, 820, 820, 0, 8, 60, 84, 0, 0, 120, 40, 96, 120, 0, 0, 30, 12, 118),
     },
     32, 35, 1, 0, 16, 86},
    {   /* Ambient: SLOOP's soft, dark kick and long, spacious percussion */
     {
        DS(DSW_SINE, DSN_NONE, DSF_LP, 0, 1, 490, 0, 0, 72, 71, 116, 0, 104, 64, 12, 74, 0, 0, 0, 0, 36, 97),
        DS(DSW_ADD, DSN_WHITE, DSF_LP, 0, 0, 864, 0, 7296, 12, 56, 86, 127, 60, 96, 25, 104, 70, 0, 0, 0, 0, 108),
        DS(DSW_SINE, DSN_WHITE, DSF_BP, 4, 0, 694, 0, 0, 0, 60, 84, 0, 0, 69, 37, 107, 90, 0, 81, 0, 0, 127),
        DS(DSW_SINE, DSN_METAL, DSF_BP, 0, 0, 892, 892, 0, 0, 60, 84, 0, 0, 110, 37, 79, 72, 0, 0, 10, 0, 90),
        DS(DSW_SINE, DSN_METAL, DSF_BP, 0, 0, 892, 892, 0, 0, 60, 84, 0, 0, 115, 49, 116, 72, 0, 0, 0, 0, 126),
     },
     {
        DS(DSW_SINE, DSN_NONE, DSF_LP, 0, 1, 490, 0, 0, 80, 71, 116, 0, 104, 84, 12, 74, 12, 0, 0, 20, 48, 101),
        DS(DSW_ADD, DSN_WHITE, DSF_LP, 0, 0, 864, 0, 7296, 20, 56, 86, 127, 60, 116, 25, 104, 82, 0, 0, 20, 12, 112),
        DS(DSW_SINE, DSN_WHITE, DSF_BP, 4, 0, 694, 0, 0, 8, 60, 84, 0, 0, 89, 37, 107, 102, 0, 81, 20, 12, 127),
        DS(DSW_SINE, DSN_METAL, DSF_BP, 0, 0, 892, 892, 0, 8, 60, 84, 0, 0, 127, 37, 79, 84, 0, 0, 30, 12, 94),
        DS(DSW_SINE, DSN_METAL, DSF_BP, 0, 0, 892, 892, 0, 8, 60, 84, 0, 0, 127, 49, 116, 84, 0, 0, 20, 12, 127),
     },
     24, 15, 1, 0, 12, 96},
    {   /* Tribal: SLOOP's low tom-like kick and snare, bright white-noise hats */
     {
        DS(DSW_SINE, DSN_WHITE, DSF_LP, 0, 0, 512, 0, 0, 72, 76, 110, 0, 124, 79, 25, 50, 30, 0, 0, 18, 36, 99),
        DS(DSW_ADD, DSN_WHITE, DSF_LP, 0, 0, 824, 0, 6528, 24, 66, 98, 57, 112, 93, 25, 76, 40, 0, 0, 30, 0, 97),
        DS(DSW_SINE, DSN_WHITE, DSF_BP, 4, 0, 694, 0, 0, 0, 60, 84, 0, 0, 74, 49, 96, 122, 0, 81, 0, 0, 118),
        DS(DSW_SINE, DSN_WHITE, DSF_BP, 0, 0, 694, 0, 0, 0, 60, 84, 0, 0, 91, 28, 58, 76, 0, 0, 0, 0, 86),
        DS(DSW_SINE, DSN_WHITE, DSF_BP, 0, 0, 760, 0, 0, 0, 60, 84, 0, 0, 84, 33, 98, 86, 0, 0, 0, 0, 108),
     },
     {
        DS(DSW_SINE, DSN_WHITE, DSF_LP, 0, 0, 512, 0, 0, 80, 76, 110, 0, 124, 99, 25, 50, 42, 0, 0, 38, 48, 103),
        DS(DSW_ADD, DSN_WHITE, DSF_LP, 0, 0, 824, 0, 6528, 32, 66, 98, 57, 112, 113, 25, 76, 52, 0, 0, 50, 12, 101),
        DS(DSW_SINE, DSN_WHITE, DSF_BP, 4, 0, 694, 0, 0, 8, 60, 84, 0, 0, 94, 49, 96, 127, 0, 81, 20, 12, 122),
        DS(DSW_SINE, DSN_WHITE, DSF_BP, 0, 0, 694, 0, 0, 8, 60, 84, 0, 0, 108, 28, 68, 96, 0, 0, 20, 12, 90),
        DS(DSW_SINE, DSN_WHITE, DSF_BP, 0, 0, 760, 0, 0, 8, 60, 84, 0, 0, 100, 33, 112, 102, 0, 0, 20, 12, 112),
     },
     32, 40, 2, 10, 14, 84},
};
#define CRD_NKIT ((uint32_t)(sizeof CRD_KITS / sizeof CRD_KITS[0]))
