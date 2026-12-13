int sub(int a, int b) {
    return a - b;
}

int main () {
    debug sub(10, 3);
    debug sub(3, 10);
    debug sub(sub(10, 3), sub(5, 2));
    return 0;
}
