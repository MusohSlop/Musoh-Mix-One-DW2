typedef struct {unsigned char pad[14];unsigned short model;} GObject;
extern int rand(void);
signed char GetFireTypeKanto(GObject *object) {
    switch(object->model) {
    case 40:return 20+(rand()%12)/4;
    case 41:return 23+(rand()%8)/4;
    case 42:return 25+(rand()%8)/4;
    case 43:return 27+(rand()%12)/4;
    default:return -1;
    }
}
signed char GetFireTypeIryou(GObject *object) {
    switch(object->model) {
    case 13:return 20+(rand()%12)/4;
    case 14:return 23+(rand()%8)/4;
    case 16:return 25+(rand()%8)/4;
    case 17:return 27+(rand()%12)/4;
    default:return -1;
    }
}
