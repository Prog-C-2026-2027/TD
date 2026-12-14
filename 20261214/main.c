#include <stdio.h>
#include <stdint.h>

#define N 20
#define A 0.9

int main(void)
{
    double y[N];

    y[0]=1.; // A^0 = 1

    for(size_t index=1 ; index<N ; index++) {
        y[index] = y[index-1] * A;
    }

    for(size_t index=0; index<N;index++) {
        printf("y[%2zu] = %p\n", index, &y[index]);
    }

    uint8_t *address = (uint8_t *)&y[0];
    for(size_t index=0; index<sizeof(double) ;index++) {
        printf("address = %p, content=%u\n", address, *address);
        address++;
    }

    double *ptr = &y[0];
    printf("ptr = %p, content=%lf\n", ptr, *ptr);
    ptr++;
    printf("ptr = %p, content=%lf\n", ptr, *ptr);

    printf("y = %p, content=%lf\n", y, *y);
    printf("y+1 = %p, content=%lf\n", y+1, *(y+1));

    return 0;
}
