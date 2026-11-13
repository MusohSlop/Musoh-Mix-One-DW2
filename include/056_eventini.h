#ifndef EVENTINI_056_H
#define EVENTINI_056_H
/* eventini.c shared declarations */
struct EventSec {
    int sec;
    int ofs;
    unsigned int size;
    int pad;
};
struct EventMotEnt {
    int pad0;
    int data;   /* motion index on load, then pointer to motion data */
    int pad8;
    int padC;
};
struct EventMotion {
    short num;
    int *buf;
    struct EventMotEnt *list;
    char *flag;                 /* 0x0c: Motion.attacks in 024_ddinit/025_dispunit */
};
extern struct EventSec event_motion_sec[][2];
extern struct EventSec event_mov_sec[][2];
extern struct EventMotion gEventMotion;
extern void SetSectorReadList(int, int, void *);
#endif
