/* Data of 367_tty.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_char tinfo[48];
static u_char wbuf[320];
static u_char rbuf[320];

/* q.3 (.bss, 272 B): function-local static, defined by its function source */
/* .bss 48 B, size from next symbol */
static u_char tinfo[48];
/* .bss 320 B, size from next symbol */
static u_char wbuf[320];
/* .bss 320 B, size from next symbol */
static u_char rbuf[320];
