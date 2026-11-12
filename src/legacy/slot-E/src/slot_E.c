/* Symbol-backed candidates; frozen original EE GCC flags. */
int GetOppositeWeapon__Fi(int weapon) {
    switch (weapon) {
    case 0x26: return 0x27;
    case 0x27: return 0x26;
    case 0x32: return 0x31;
    case 0x31: return 0x32;
    default: return weapon;
    }
}
