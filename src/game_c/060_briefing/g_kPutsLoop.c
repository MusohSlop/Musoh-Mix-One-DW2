/* briefing.c: g_kPutsLoop */
extern void KPutsStandard(void);
extern void KWindowPos(int x, int y);
extern void KPutsLoop(int count);

void g_kPutsLoop(int count)
{
    KPutsStandard();
    KWindowPos(0x260, 0x190);
    KPutsLoop(count);
}
