typedef struct MatrixSetup {
    unsigned char reserved_000[0x980];
    unsigned int field_980;
    unsigned int field_984;
    unsigned int field_988;
    unsigned int field_98c;
    unsigned int field_990;
    unsigned int field_994;
    float field_998;
    unsigned int field_99c;
    unsigned int field_9a0;
    float field_9a4;
    float field_9a8;
    unsigned int field_9ac;
    float field_9b0;
    unsigned int field_9b4;
    float field_9b8;
    unsigned int field_9bc;
    float field_9c0;
    float field_9c4;
    float field_9c8;
    unsigned int field_9cc;
    unsigned int field_9d0;
    unsigned int field_9d4;
    unsigned int field_9d8;
    unsigned int field_9dc;
    unsigned int field_9e0;
    unsigned int field_9e4;
    unsigned int field_9e8;
    unsigned int field_9ec;
    unsigned int field_9f0;
    unsigned int field_9f4;
    unsigned int field_9f8;
    unsigned int field_9fc;
    unsigned char reserved_a00[0x40];
    unsigned int field_a40;
    unsigned int field_a44;
    unsigned int field_a48;
    unsigned int field_a4c;
    unsigned char reserved_a50[0x40];
    unsigned int field_a90;
    unsigned int field_a94;
    unsigned int field_a98;
    unsigned int field_a9c;
} MatrixSetup;

void send_matrix_setup(MatrixSetup *setup)
{
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  /* PC: no VIF quadword or GIF tag */
#else
    setup->field_980 = 0x1000404U;
#endif
    setup->field_984 = 0x0U;
    setup->field_988 = 0x0U;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  /* PC: no VIF quadword or GIF tag */
#else
    setup->field_98c = 0x6c05000cU;
#endif
    setup->field_990 = 0x0U;
    setup->field_994 = 0x0U;
    setup->field_998 = 1.0f;
    setup->field_99c = 0x0U;
    setup->field_9a0 = 0x0U;
    setup->field_9a4 = 1.0f;
    setup->field_9a8 = 1.0f;
    setup->field_9ac = 0x0U;
    setup->field_9b0 = 1.0f;
    setup->field_9b4 = 0x0U;
    setup->field_9b8 = 1.0f;
    setup->field_9bc = 0x0U;
    setup->field_9c0 = 1.0f;
    setup->field_9c4 = 1.0f;
    setup->field_9c8 = 1.0f;
    setup->field_9cc = 0x0U;
    setup->field_9dc = 0x4U;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  /* PC: no VIF quadword or GIF tag */
#else
    setup->field_9d8 = 0x24242421U;
    setup->field_9d4 = 0x912a4000U;
    setup->field_9d0 = 0x8028U;
    setup->field_9e0 = 0x3000014U;
#endif
    setup->field_9e4 = 0x0U;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  /* PC: no VIF quadword or GIF tag */
#else
    setup->field_9e8 = 0x20001f4U;
#endif
    setup->field_9ec = 0x0U;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  /* PC: no VIF quadword or GIF tag */
#else
    setup->field_9f0 = 0x1000404U;
#endif
    setup->field_9f4 = 0x0U;
    setup->field_9f8 = 0x0U;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  /* PC: no VIF quadword or GIF tag */
#else
    setup->field_9fc = 0x6c040004U;
    setup->field_a40 = 0x1000404U;
#endif
    setup->field_a44 = 0x0U;
    setup->field_a48 = 0x0U;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  /* PC: no VIF quadword or GIF tag */
#else
    setup->field_a4c = 0x6c040000U;
    setup->field_a90 = 0x1000404U;
#endif
    setup->field_a94 = 0x0U;
    setup->field_a98 = 0x0U;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  /* PC: no VIF quadword or GIF tag */
#else
    setup->field_a9c = 0x6c040008U;
#endif
}
