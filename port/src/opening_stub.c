/* port/src/opening_stub.c: the attract opening, not yet available in the PC build (PC build only).

   The opening (RunOpening and the CScene00..10 classes) is C++ that calls virtual functions through the
   GCC 2.9 vtables in the data sources; the PC compiler lowers those calls with its own ABI, so the first virtual
   call jumped to nothing (docs/pc_port/cxx_abi.md, option A converts these files). Until then this definition
   replaces the game's (pc_link weakens a game copy of a symbol port/ defines) and reports what RunOpening reports
   when its scene cannot start (-1): the title screen carries on instead of crashing when it times out. main()
   (002_main, PC guard) takes that -1 as "nothing was shown", not as the player's START, and goes on to the attract
   demo, which follows the opening on the PS2. */
#ifndef DW2_OPENING_REAL
void dw2_log(const char *a, const char *b);

int RunOpening(void *info, int offset_x, int offset_y)
{
    static int reported;
    (void)info;
    (void)offset_x;
    (void)offset_y;
    if (!reported++)
        dw2_log("the attract opening is not in the PC build yet (C++ ABI work); returning to the title", 0);
    return -1;
}
#endif
