int main ()
{
    int x;
    x = 1;
    {
        int x;
        x = 2;
        debug x;
    }
    debug x;
    {
        int x;
        x = 3;
        debug x;
    }
    debug x;
}
