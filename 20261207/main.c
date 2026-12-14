#include <stdio.h>
#include <unistd.h>
#include <stdbool.h>

#define GRID_HEIGHT 20
#define GRID_WIDTH 30

#define ROW_START 3
#define COL_START 7

#define TARGET_ROW 14
#define TARGET_COL 16

#define _DEFAULT_SOURCE

bool find_ball_in_grid(bool g[GRID_HEIGHT][GRID_WIDTH], int *row, int *col)
{
    for (*row = 0; *row < GRID_HEIGHT; (*row)++)
    {
        for (*col = 0; *col < GRID_WIDTH; (*col)++)
        {
            if (g[*row][*col])
                return true;
        }
    }
    return false;
}

void display_grid(bool g[GRID_HEIGHT][GRID_WIDTH])
{

    putchar('+');
    for (size_t row = 0; row < GRID_WIDTH; row++)
        putchar('-');
    puts("+");

    for (size_t row = 0; row < GRID_HEIGHT; row++)
    {
        putchar('|');
        for (size_t col = 0; col < GRID_WIDTH; col++)
        {
            if (g[row][col])
                putchar('O');
            else if (row == TARGET_ROW && col == TARGET_COL)
                putchar('X');
            else
                putchar(' ');
        }
        puts("|");
    }
    putchar('+');
    for (size_t row = 0; row < GRID_WIDTH; row++)
        putchar('-');
    puts("+");
}

void update_grid(bool g[GRID_HEIGHT][GRID_WIDTH])
{
    static int delta_col = 1;
    static int delta_row = 1;
    int row = 0;
    int col = 0;
    bool ret = find_ball_in_grid(g, &row, &col);
    if (!ret)
        return;
    g[row][col] = false;

    if (row == GRID_HEIGHT - 1 || row == 0)
        delta_row = -delta_row;
    if (col == GRID_WIDTH - 1 || col == 0)
        delta_col = -delta_col;
    row += delta_row;
    col += delta_col;
    g[row][col] = true;
}

int main(void)
{
    bool grid[GRID_HEIGHT][GRID_WIDTH] = {0};
    grid[ROW_START][COL_START] = true;
    size_t loop_count = 0;
    int row = 0;
    int col = 0;
    while (true)
    {
        printf("\033[2J\033[H");
        printf("loop %zu\n", loop_count++);
        bool ret = find_ball_in_grid(grid, &row, &col);
        if (ret)
            printf("%3d,%3d\n", row, col);
        else
            printf("no true value in grid\n");
        display_grid(grid);

        if (ret && row == TARGET_ROW && col == TARGET_COL)
        {
            printf("target reached after %zu moves\n", loop_count - 1);
            break;
        }

        update_grid(grid);
        usleep(100000);

    }
    return 0;
}
