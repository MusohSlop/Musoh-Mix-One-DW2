/* Data of 066_gameflow.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


extern u_char flow_stage_data[30];

/* .data 30 B */
u_char flow_stage_data[30] = {
    0x00, 0x00, 0x01, 0x00, 0x02, 0x00, 0x04, 0x01, 0x07, 0x01, 0x00, 0x00,
    0x01, 0x00, 0x04, 0x00, 0x05, 0x00, 0x06, 0x00, 0x00, 0x00, 0x01, 0x00,
    0x03, 0x00, 0x06, 0x01, 0x07, 0x00
};
