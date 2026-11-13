/* briefing.c: g_kPutsLoop */
extern void KPutsStandard(void);
extern void KWindowPos(int x, int y);
extern int KPutsLoop(char *text);

/* returning the callee's value keeps the plain jal/jr (no sibcall), as in the original */
int g_kPutsLoop(char *text)
{
    KPutsStandard();
    KWindowPos(0x260, 0x190);
    return KPutsLoop(text);
}
