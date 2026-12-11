/* dp-bit.c: the libgcc DPBIT object, config/fp-bit.c without FLOAT */
#define FLOAT_BIT_ORDER_MISMATCH
#define US_SOFTWARE_GOFAST
#define NO_DENORMALS
#define FP_BIT_ALL
#include "fp-bit.h"
#include "fp-bit-body.h"
