extern unsigned long long eventTable;

int CheckMobjEventFlag(int no)
{
    return (eventTable >> (no & 0x1f)) & 1;
}
