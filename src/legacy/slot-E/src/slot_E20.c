int GetLeaderArea__Fi(int leader) {
    switch (leader) {
    case 3: case 7: case 8: case 13: case 19: case 24: case 26: return 0;
    case 9: case 15: case 17: case 20: case 21: case 22: case 23: case 25: return 1;
    case 0: case 1: case 5: case 10: case 11: case 12: case 14: case 18: return 2;
    case 4: case 16: case 27: return 3;
    case 6: return 4;
    case 2: return 5;
    default: return 0;
    }
}
