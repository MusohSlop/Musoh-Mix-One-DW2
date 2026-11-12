int GetWeaponType__Fii(int leader, int weapon) {
    switch (leader) {
    case 0: case 5: case 14: return weapon == 6 ? 2 : 0;
    case 1: case 3: case 10: case 16: case 17: return weapon == 6 ? 2 : 1;
    case 2: case 6: case 7: case 8: case 9: case 11: case 12: case 13: case 18: case 19: case 21: case 22: case 23: case 24: case 26: case 27: case 33: case 34: case 36: case 37: case 42: case 45: case 46: case 47: case 48: return 2;
    case 15: case 25: case 35: case 38: case 39: case 49: case 50: case 51: return 3;
    case 4: return weapon == 6 ? 2 : 3;
    case 20: return (weapon == 2 || weapon == 6) ? 2 : 3;
    case 40: case 43: case 44: return 0;
    case 31: case 32: case 41: case 52: return 1;
    default: return 2;
    }
}
