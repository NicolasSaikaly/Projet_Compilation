int f() {
    int x;
    x = 10;
    return x;
}

int g() {
    int x, y;
    y = 3;
    x = y * 2;
    return x;
}

int main () {
    int x;
    x = 1;
    debug f();
    debug g();
    debug x;
    return 0;
}
