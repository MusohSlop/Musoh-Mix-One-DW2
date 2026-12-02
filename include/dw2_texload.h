/* dw2_texload.h: the texture loaders hand their texels to the PC build's texture table (native plan Step 5;
   port/src/texstore.c, docs/pc_port/native/textures.md).

   DW2_TEXTURE_LOAD(base, width, format, x, y, w, h, texels): the texels a loader sends to texture or palette slot
   `base` (the block address its TEX0 names: TBP0 or CBP), `width` in 64-pixel units, `format` the GS's (0 32-bit,
   1 24-bit, 2 16-bit, 0x13 8-bit, 0x14 4-bit), at (x, y) of the slot, w x h texels as the file holds them (rows,
   packed: a 4-bit texel in the low nibble first), for a loader that sends them at once and waits. The loader still
   sends them to the GS as before (the transfer says where, in a frame's order, the new texels take effect); the
   table keeps them under the names the game's draws give them, so a draw never reads GS memory for them.

   DW2_TEXTURE_SOURCE(trxreg, texels): a load put into a display list (the opening's CTexture::WriteFrameBuffer),
   which the stream plays later: its transfer set-up's TRXREG word (`trxreg`, a u64 lvalue) names the texels in bits
   12-31, which the GS does not read; the stream reads them when it reaches the transfer.

   On the PS2 both are nothing, so every unit compiles to the same bytes. */
#ifndef DW2_TEXLOAD_H
#define DW2_TEXLOAD_H
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#ifdef __cplusplus
extern "C" {
#endif
void dw2_texture_load(int base, int width, int format, int x, int y, int w, int h, const void *texels);
unsigned int dw2_texture_source(const void *texels);
#ifdef __cplusplus
}
#endif
#define DW2_TEXTURE_LOAD(base, width, format, x, y, w, h, texels) \
    dw2_texture_load((int)(base), (int)(width), (int)(format), (int)(x), (int)(y), (int)(w), (int)(h), (texels))
#define DW2_TEXTURE_SOURCE(trxreg, texels) \
    ((trxreg) = ((trxreg) & ~0xfffff000ull) | (unsigned long long)dw2_texture_source(texels) << 12)
#else
#define DW2_TEXTURE_LOAD(base, width, format, x, y, w, h, texels) ((void)0)
#define DW2_TEXTURE_SOURCE(trxreg, texels) ((void)0)
#endif
#endif
