int dbl(int n) {
    return 2 * n;
}

int main () {
    debug -dbl(3);
    debug !dbl(0);
    debug dbl(1 + 2) * dbl(2);
    return 0;
}
