int GetWeaponID__Fii(int leader,int weapon) {
    switch(leader) {
    case 5: return weapon == 6 ? 47 : 40;
    case 10: return weapon == 6 ? 47 : 41;
    case 1: return weapon == 6 ? 46 : 31;
    case 8: return 36;
    case 26: return (weapon == 2 || weapon == 6) ? 46 : 33;
    case 7: case 9: return 46;
    case 13: return (weapon == 2 || weapon == 5 || weapon == 6) ? 46 : 42;
    case 21: return 37;
    case 15: return weapon == 6 ? 47 : 39;
    case 25: return weapon == 6 ? 47 : 51;
    case 4: return weapon == 6 ? 47 : 50;
    case 12: return weapon == 2 ? 47 : 48;
    case 24: return 34;
    case 16: return weapon == 6 ? 46 : 32;
    case 20: return (weapon == 2 || weapon == 6) ? 47 : 35;
    case 2: case 6: case 18: case 19: case 22: case 23: case 27: return 47;
    case 0: return weapon == 6 ? 47 : 44;
    case 11: return weapon == 6 ? 47 : 46;
    case 3: return weapon == 6 ? 47 : 52;
    case 17: return weapon == 6 ? 47 : 52;
    case 14: return weapon == 6 ? 47 : 44;
    default: return 46;
    }
}
