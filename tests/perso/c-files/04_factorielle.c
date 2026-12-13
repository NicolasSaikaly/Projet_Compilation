int fact(int n) {
    if (n <= 1) return 1;
    return n * fact(n - 1);
}

int main () {
    debug fact(1);
    debug fact(5);
    debug fact(10);
    return 0;
}
