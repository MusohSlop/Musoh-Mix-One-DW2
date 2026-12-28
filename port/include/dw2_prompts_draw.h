/* dw2_prompts_draw.h: the button prompts of the device in use, in the game's own texts (port/src/prompts.c; PC build
   only). The game's texts say "press the X button" with the PS2 pad's signs and names; a text about to be drawn is
   offered here first, and when it names a button it is drawn here instead, with the button's symbol in the place of
   the sign or the name and the rest of the line moved to fit. The texts themselves, and all the game computes from
   them, stay as they are. */
#ifndef DW2_PROMPTS_DRAW_H
#define DW2_PROMPTS_DRAW_H
#ifdef __cplusplus
extern "C" {
#endif

/* one of a text's sprites: `name` its buffer (what the draws are named by, dw2_draw2d.h; 0: the caller has a recording
   open), `w` its words from TEX0 on (TEX0, PRIM, four corners of colour, texel and position), and the n characters it
   shows, evenly spaced, by the codes the text has. */
typedef struct dw2_prompt_glyph {
    const void *name;
    const unsigned long long *w;
    const unsigned short *code;
    int n;
    int x;                              /* (a running line, dw2_prompt_line.period) the left edge, in pixels */
} dw2_prompt_glyph;

typedef struct dw2_prompt_line {
    void *packet;                       /* the frame's packet */
    const unsigned long long *env;      /* the drawing state the text is drawn with: value and register pairs */
    int env_n;
    int lines;                          /* the screen's lines a unit of y is (the game's gResV_div) */
    int option;                         /* 1: the option screen's letters (capitals; X and O are the signs) */
    int centred;                        /* 1: the text is one line in the middle of its window */
    int left;                           /* the drawing coordinate of the 640's left edge (gScreenX) */
    int period, from, span;             /* a line that runs across the picture: it comes again after `period` pixels,
                                           and shows from `from` for `span` */
} dw2_prompt_line;

/* 1 to 5 (DW2_PROMPT_*) when prompts of another kind than the game's own are to be shown now, or 0 */
int dw2_prompts_on(void);
/* draws a text of n sprites if it names a button: returns 0, and has drawn nothing, when it does not */
int dw2_prompts_text(const dw2_prompt_line *line, const dw2_prompt_glyph *g, int n);
/* The symbol of the pad's button `button` (by bit, dw2_host_api.bind) with its left edge at x (drawing coordinates),
   its top at y, h high (in the picture's units of y, each `lines` lines); rgba: the colour a white letter there would
   have. Returns its width; only that when line is 0. */
float dw2_prompts_symbol(const dw2_prompt_line *line, const void *name, int button, float x, float y, float h, int lines,
                         unsigned int rgba);
/* which character a text's sprite shows (PutKanji): by the sprite's packet, and in Japan's release by the cell of the
   letters' sheet it was put in (a sprite there shows several) */
extern unsigned short dw2_prompts_cell[2048];
/* the texts put in the middle of their window (PutKanji), by the text's number */
extern unsigned char dw2_prompts_centred[256];
/* the pad button whose symbol stands before a text (the CONTROLLER page's EDIT), by the text's number: 1 + the button's
   bit, 0 none (as every new text begins) */
extern unsigned char dw2_prompts_beside[256];
/* that symbol, for a text that begins at x and stands from y0 to y1; not where the picture of the PS2 pad shows it */
void dw2_prompts_beside_draw(const dw2_prompt_line *line, const void *name, int beside, float x, float y0, float y1,
                             unsigned int rgba);

#ifdef __cplusplus
}
#endif
#endif
