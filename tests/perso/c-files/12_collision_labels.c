int start() { return 1; }
int loop0() { return 2; }
int loopend0() { return 3; }
int ifend0() { return 4; }
int skipelse0() { return 5; }
int main() {
    int i;
    i = 0;
    while (i < 1) {
        if (start()) {
            debug loop0() + loopend0() + ifend0() + skipelse0();
        } else { debug 0; }
        i = i + 1;
    }
    debug start();
    return 0;
}
