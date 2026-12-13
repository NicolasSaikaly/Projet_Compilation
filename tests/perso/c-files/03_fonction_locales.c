int somme(int n) {
    int s, i;
    s = 0;
    for (i = 1; i <= n; i = i + 1)
        s = s + i;
    return s;
}

int main () {
    debug somme(10);
    debug somme(0);
    return 0;
}
