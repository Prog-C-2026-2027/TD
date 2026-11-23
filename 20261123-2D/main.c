#include <stdio.h>
#include <stdint.h>

#define ROWS 3
#define COLS 4

void init_matrix(int rows, int cols, uint8_t f[rows][cols], uint8_t default_value)
{
    for (int row = 0; row < rows; row++)
    {
        for (int col = 0; col < cols; col++)
        {
            f[row][col] = default_value;
        }
    }
}

void display_matrix(int rows, int cols, uint8_t f[rows][cols])
{
    for (int row = 0; row < rows; row++)
    {
        printf("%02X", f[row][0]);
        for (int col = 1; col < cols; col++)
        {
            printf(" %02X", f[row][col]);
        }
        puts(""); // printf("\n");
    }
}

int main(void)
{
    uint8_t f[ROWS][COLS];

    init_matrix(ROWS, COLS, f, 0);
    display_matrix(ROWS, COLS, f);

    return 0;
}
