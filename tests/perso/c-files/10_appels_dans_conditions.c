int pair(int n) {
    return n % 2 == 0;
}

int main () {
    int i;
    for (i = 0; i < 6; i = i + 1) {
        if (pair(i)) debug i;
    }
    i = 0;
    while (pair(i) || i < 3) {
        debug 100 + i;
        i = i + 1;
    }
    return 0;
}
