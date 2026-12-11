/* Profile note: cc 2.9-ee-990721 (EE_DI unit; the 991111 frontend pads the DI loop with its own
   short-loop NOPs), as 2.9-ee-991111a. heap_ptr is the function-local static heap_ptr.27. */
#include "364_glue.h"
#include "ee_macros.h"

extern char end[];
extern void *EndOfHeap(void);

void *sbrk(int incr)
{
    static char *heap_ptr = end;
    int eie;
    char *next, *prev;

    EE_MFC0_STATUS(eie);
    eie &= 0x10000;
    if (eie)
        EE_DI();
    next = heap_ptr + incr;
    if ((char *)EndOfHeap() < next) {
        *__errno() = 12;
        EE_EI();
        return (void *)-1;
    }
    prev = heap_ptr;
    heap_ptr = next;
    if (eie)
        EE_EI();
    return prev;
}
