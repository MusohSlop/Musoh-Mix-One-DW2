#include "370_sifrpc.h"

sceSifServeData *_search_svdata(unsigned int command, RpcDataTable *data)
{
    sceSifQueueData *queue;
    sceSifServeData *serve;

    queue = data->active_queue;
    while (queue) {
        serve = queue->link;
        while (serve) {
            if (serve->command == command)
                return serve;
            serve = serve->link;
        }
        queue = queue->next;
    }
    return 0;
}
