#include "046_situmes.h"

int set_situation_data(int id, int kind, int timer, float x, float z)
{
    return situ_push_message_index(id, kind, timer, x, z);
}
