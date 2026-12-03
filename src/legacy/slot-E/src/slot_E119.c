#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the game object's list and pobj pointers named (general_object_clip2's Gobject) */
typedef struct {void *dw2_prev,*dw2_next,*dw2_pobj;unsigned char pad[2];unsigned short model;} GObject;
#else
typedef struct {unsigned char pad[14];unsigned short model;} GObject;
#endif
extern int rand(void);
signed char GetFireTypeSekiheki(GObject *object) {
    switch(object->model) {
    case 17:return 0;
    case 18:return 1;
    case 19:return 2;
    case 20:return 3;
    case 21:return 4;
    case 22:return 5;
    case 23:return 6;
    case 24:return 7;
    case 25:return 8;
    case 35:return 9+(rand()%8)/4;
    case 36:return 11+(rand()%8)/4;
    case 37:return 13+(rand()%8)/4;
    case 38:return 15+(rand()%8)/4;
    case 44:return 17+(rand()%12)/4;
    default:return -1;
    }
}
