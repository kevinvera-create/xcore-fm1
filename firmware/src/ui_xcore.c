/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 X-CORE Audio Team / Hügelton Instruments */
/* X-CORE Visual System: retrofuturistic spacecraft cockpit / 80s-90s space station theme.
 * Tactical avionics panels, segmented LED meters, radar scope grids, rack bezel frames,
 * and military cockpit status lamps. Designed for pure hardware instrument feel, zero clutter,
 * strict margin compliance and 240x240 LCD pixel precision. Included by ui_graph.c. */

#pragma once
#include <stdint.h>

/* tactical cockpit panel rule with calibration tick marks (strictly 1 px high within canvas) */
static void xc_rule(int32_t y)
{
    int32_t x;
    cv_rect(2, y, 236, 1, T_LINE);
    /* calibration ticks every 16 px, major markers at 48 px intervals */
    for (x = 8; x < 232; x += 16)
        cv_rect(x, y, 1, 1, (x % 48 == 0) ? T_MID : T_DIM);
}

/* avionics instrument module frame (for knob cards and panels) */
static void xc_card_frame(int32_t x, int32_t y, int32_t w, int32_t h, uint16_t fill, int hot)
{
    /* base module surface */
    cv_rect(x, y, w, h, fill);

    if (hot) {
        /* active telemetric card: highlighted bezel and illuminated top edge */
        cv_frame(x, y, w, h, T_THEME);
        cv_rect(x + 1, y, w - 2, 1, T_TEXT);
        /* rack chassis corner rivets */
        cv_rect(x + 2, y + 2, 1, 1, T_INK);
        cv_rect(x + w - 3, y + 2, 1, 1, T_INK);
        cv_rect(x + 2, y + h - 3, 1, 1, T_INK);
        cv_rect(x + w - 3, y + h - 3, 1, 1, T_INK);
    } else {
        /* idle module: subtle alloy bezel with chassis rivets */
        cv_frame(x, y, w, h, T_LINE);
        cv_rect(x + 1, y, w - 2, 1, ux_mix(T_SURF, T_TEXT, 20));
        /* corner mounting screws */
        cv_rect(x + 2, y + 2, 1, 1, T_DIM);
        cv_rect(x + w - 3, y + 2, 1, 1, T_DIM);
        cv_rect(x + 2, y + h - 3, 1, 1, T_DIM);
        cv_rect(x + w - 3, y + h - 3, 1, 1, T_DIM);
    }
}

/* physical LED bar segment meter for values and gauges */
static void xc_segments(int32_t x, int32_t y, int32_t w, int32_t ratio, int hot, uint16_t col)
{
    /* segments: 3 px wide with 1 px dark gap */
    int32_t n = (w - 1) / 4;
    int32_t lit = (n * (ratio > 1000 ? 1000 : ratio < 0 ? 0 : ratio) + 500) / 1000;
    int32_t k;
    if (lit < 1 && ratio >= 0) lit = 1;

    for (k = 0; k < n; k++) {
        int32_t sx = x + k * 4;
        if (k < lit) {
            /* illuminated segment with phosphor highlight on top line */
            cv_rect(sx, y, 3, 1, hot ? T_TEXT : ux_mix(col, T_TEXT, 40));
        } else {
            /* dark LED slot */
            cv_rect(sx, y, 3, 3, hot ? ux_mix(T_THEME, T_INK, 70) : ux_mix(T_SURF, T_LINE, 55));
        }
        if (k > 0 && sx < x + w) {
            /* 1px dark separator notch between segments */
            cv_rect(sx - 1, y, 1, 3, T_BG);
        }
    }
}

/* cockpit status warning lamp (tactical REC indicator) */
static void xc_rec_lamp(int32_t cx, int32_t cy, int full)
{
    /* outer protective bezel ring */
    cv_rect(cx - 4, cy - 3, 9, 7, T_SURF);
    cv_frame(cx - 4, cy - 3, 9, 7, T_LINE);

    /* glowing red/amber lamp core */
    uint16_t core = full ? T_REC : ux_mix(T_REC, T_BG, 40);
    cv_rect(cx - 2, cy - 2, 5, 5, core);
    cv_rect(cx - 1, cy - 1, 3, 3, T_TEXT);   /* central high-intensity filament dot */
}

/* telemetry track lane frame on HOME screen */
static void xc_home_lane(int32_t x, int32_t y, int32_t w, int32_t h, uint16_t lane, int sel, uint16_t col)
{
    cv_rect(x, y, w, h, lane);
    if (sel) {
        /* selected flight channel: illuminated border with bus lead */
        cv_frame(x, y, w, h, col);
        cv_rect(x, y, 3, h, col);             /* active bus indicator bar */
        cv_rect(x + w - 3, y, 3, h, col);
    } else {
        /* standby channel: clean sub-panel dividing borders */
        cv_rect(x, y, w, 1, T_LINE);
        cv_rect(x, y + h - 1, w, 1, T_LINE);
        /* rack ear slots on borders */
        cv_rect(x + 1, y + h / 2 - 2, 2, 4, T_DIM);
    }
}

/* sequencer step LED display element */
static void xc_step_led(int32_t x, int32_t cy, int32_t w, int32_t h, const step_t *st, uint16_t on, uint16_t off, int sel)
{
    if (step_on(st) || st->hit) {
        /* trigger step: solid bright LED element with phosphor bezel */
        cv_rect(x, cy, w, h, on);
        cv_rect(x + 1, cy + 1, w - 2, 1, ux_mix(on, T_TEXT, 70));
    } else if (step_tie(st)) {
        /* tie note: continuous pulse link bridge */
        cv_rect(x - 1, cy + h / 2 - 1, w + 2, 2, on);
        cv_rect(x, cy + h / 4, w, h / 2, ux_mix(on, sel ? T_THEME : T_SURF, 60));
    } else {
        /* empty slot: precision alignment notch */
        cv_rect(x, cy, w, h, off);
        cv_rect(x + w / 2, cy + h / 2, 1, 1, ux_mix(off, T_TEXT, 30));
    }
}

/* vector sweep playhead indicator */
static void xc_playhead(int32_t x, int32_t y, int32_t h, int sel)
{
    /* vertical sweep beam */
    cv_rect(x - 2, y + 1, 1, h - 2, sel ? T_INK : T_ACCENT);
    /* top and bottom tactical scan pointers */
    cv_rect(x - 3, y + 1, 3, 1, sel ? T_INK : T_ACCENT);
    cv_rect(x - 3, y + h - 2, 3, 1, sel ? T_INK : T_ACCENT);
}

/* oscilloscope / radar scope tactical grid */
static void xc_scope_grid(int32_t x, int32_t y, int32_t w, int32_t h)
{
    int32_t mid_y = y + h / 2;
    int32_t mid_x = x + w / 2;
    int32_t i;

    /* horizontal dotted centerline */
    for (i = x; i < x + w; i += 4)
        cv_rect(i, mid_y, 2, 1, T_LINE);

    /* vertical dotted centerline */
    for (i = y; i < y + h; i += 4)
        cv_rect(mid_x, i, 1, 2, T_LINE);

    /* 4 corner alignment crosses (HUD reticle marks) */
    cv_rect(x + 4, y + 4, 6, 1, T_DIM);
    cv_rect(x + 4, y + 4, 1, 6, T_DIM);

    cv_rect(x + w - 10, y + 4, 6, 1, T_DIM);
    cv_rect(x + w - 5, y + 4, 1, 6, T_DIM);

    cv_rect(x + 4, y + h - 5, 6, 1, T_DIM);
    cv_rect(x + 4, y + h - 10, 1, 6, T_DIM);

    cv_rect(x + w - 10, y + h - 5, 6, 1, T_DIM);
    cv_rect(x + w - 5, y + h - 10, 1, 6, T_DIM);
}

/* tactical radar HUD and 6-channel flight avionics telemetry display */
static void xc_radar_hud(const int16_t *levels)
{
    int32_t foot = (int32_t)cv_h - 24;   /* safe baseline within panel cell limits */
    int32_t cy = (int32_t)cv_h / 2 - 6;
    uint32_t k;
    int32_t r;

    /* draw tactical cockpit scope background reticle (well inside cell bounds) */
    xc_scope_grid(16, 6, 208, (int32_t)cv_h - 26);

    /* center radar circular rings (HUD targeting scan) */
    for (r = 12; r <= 28; r += 16) {
        int32_t cx = 120, a;
        for (a = -r; a <= r; a += 4) {
            cv_rect(cx + a, cy - r, 2, 1, T_LINE);
            cv_rect(cx + a, cy + r, 2, 1, T_LINE);
            cv_rect(cx - r, cy + a, 1, 2, T_LINE);
            cv_rect(cx + r, cy + a, 1, 2, T_LINE);
        }
    }

    /* 6 telemetry bars: one per audio channel T1..T6 */
    for (k = 0; k < NTRK; k++) {
        int32_t bx = 26 + (int32_t)k * 34;   /* 6 channels evenly spaced across screen */
        int32_t lv = levels ? levels[k] : 0;  /* audio peak level 0..1000 */
        int32_t segs = (lv * 10 + 500) / 1000;
        int32_t s;
        char num[2] = {(char)('1' + k), 0};

        if (segs > 10)
            segs = 10;

        /* channel identifier at base: sits at foot + 2, well within cell boundary */
        cv_text(bx + 1, foot + 2, &AF_S, num, k == song.sel ? T_TEXT : T_DIM);

        /* 10-step avionics LED tower */
        for (s = 0; s < 10; s++) {
            int32_t sy = foot - (s + 1) * 6;
            if (s < segs) {
                /* lit segment with active channel phosphor */
                uint16_t c = (s >= 8) ? T_ACCENT : T_TRK(k);
                cv_rect(bx, sy, 8, 4, c);
                cv_rect(bx + 1, sy + 1, 6, 1, T_TEXT);   /* central hot spot */
            } else {
                /* unlit dark LED segment socket */
                cv_rect(bx, sy, 8, 4, ux_mix(T_SURF, T_BG, 40));
            }
        }
    }
}
