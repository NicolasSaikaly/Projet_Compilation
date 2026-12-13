int inc(int a) {
    a = a + 1;
    return a;
}

int main () {
    int x;
    x = 5;
    debug inc(x);
    debug x;
    return 0;
}
