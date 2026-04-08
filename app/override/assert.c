void __assert_func(const char *file, int line, const char *func, const char *expr)
{
    while (1);
}

void __aeabi_assert(const char *expr, const char *file, int line)
{
    (void)expr;
    (void)file;
    (void)line;

    while (1)
    {
    }
}
