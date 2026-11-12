/* Names and offsets come from the original ELF symbols and instructions. */
typedef unsigned int u32;
typedef unsigned long long u64;

typedef struct AlphaRender {
    unsigned char reserved_00[0x30];
    u64 blend;
    unsigned char reserved_38[0xa4];
    u32 alpha;
} AlphaRender;

typedef struct AlphaUnit {
    unsigned char reserved_00[0x10];
    AlphaRender *first;
    AlphaRender *second;
} AlphaUnit;

void UnitAlphaOff(AlphaUnit *unit)
{
    AlphaRender *render = unit->first;
    render->blend = 0x88;
    render->alpha = 0x80;
    render = unit->second;
    render->blend = 0x88;
    render->alpha = 0x80;
}

void SetUnitAlpha(AlphaUnit *unit, unsigned char alpha)
{
    AlphaRender *render = unit->first;
    render->blend = 0x44;
    render->alpha = alpha;
    render = unit->second;
    render->blend = 0x44;
    render->alpha = alpha;
}

void end_mainsprt(void)
{
}
