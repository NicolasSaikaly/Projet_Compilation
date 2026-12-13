int main ()
{
    int a, b, c;
    a = b = c = 4;
    debug a;
    debug b;
    debug c;
    a = (b = 2) + 1;
    debug a;
    debug b;
}
