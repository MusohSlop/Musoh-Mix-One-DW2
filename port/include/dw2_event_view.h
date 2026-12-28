/* Real-time event cameras. The game composes its shots for the middle
   of a 640-column field, between two 32-line CinemaScope tiles. */
#ifndef DW2_EVENT_VIEW_H
#define DW2_EVENT_VIEW_H

enum { DW2_EVENT_BAR = 32 };

/* The simulation reads PROJECTION and GsVCMATRIX for sound, effects
   and the first chase-camera step after an event. The stage, actor and
   particle renderers share this separate projection for the picture. */
extern float dw2_picture_projection;

int dw2_pc_wide(void);
void dw2_event_actors(void);
int dw2_stage_event(void);

static __inline__ int dw2_wide_event(unsigned int mode, int pad)
{
    /* Bit 0x10 restores the battle camera while the fade is still up. */
    return (mode & 0x12) == 2 && pad > 0;
}

/* Uniformly fit the entire scripted aperture into the wider field. Stop
   at the top and bottom of the shot, even on ultrawide. Keep the extra
   columns beyond that point. Work in field lines for both NTSC and PAL. */
static __inline__ float dw2_event_zoom(int pad, int lines)
{
    float fit_width, fit_height;
    if (pad <= 0 || lines <= 2 * DW2_EVENT_BAR)
        return 1.0f;
    fit_width = (320.0f + pad) / 320.0f;
    fit_height = (float)lines / (lines - 2 * DW2_EVENT_BAR);
    return fit_width < fit_height ? fit_width : fit_height;
}

/* Number of whole lines still outside the shot. Round outwards so a
   partially visible line is kept. The original bar animation scales to
   this space without changing the camera while the bars move. */
static __inline__ int dw2_event_bar(int pad, int lines)
{
    int spare = 320 * DW2_EVENT_BAR - pad * (lines / 2 - DW2_EVENT_BAR);
    return spare > 0 ? spare / 320 : 0;
}

#endif
