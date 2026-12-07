#include <stdio.h>
#include <math.h>

#define TAB_SIZE 10

size_t my_strlen(char *s);

size_t my_strlen(char *s)
{

    size_t count = 0;
    while (s[count] != '\0')
    {
        count++;
    }
    return count;
}

void my_puts(char *s)
{
    while (*s != '\0')
    {
        putchar(*s);
        s++;
    }
    putchar('\n');
}

void my_printf(char *fmt, int i)
{
    int e = 0;
    int d = 0;
    int digit = 0;

    while (*fmt != '%')
    {
        putchar(*fmt);
        fmt++;
    }

    ////////////////// ICI : *fmt == '%'
    fmt++;
    switch (*fmt)
    {
    case 'd':
        e = log10(i);
        d = pow(10, e);
        do {
            digit = i / d;
            putchar(digit + '0');
            i=i%d;
            d=d/10;
        }
        while(i);
        putchar('\n');
        break;
    default:
        break;
    }
}

int main(void)
{

    char s1[TAB_SIZE] = "hello";
    for (int index = 0; index < TAB_SIZE; index++)
    {
        printf("%3d %c\n", s1[index], s1[index]);
    }
    printf("s1 table size  = %lu bytes.\n", sizeof(s1) / sizeof(char));
    printf("s1 string size = %lu bytes.\n", my_strlen(s1));
    my_puts("Hello World.");
    int i = 1234567;
    my_printf("Albert = %d", i);
}