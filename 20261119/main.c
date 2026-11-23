#include <stdio.h>

#define NUM_STUDENTS 4

int init_table(double t[], int num_cells, const double value)
{
    if (NULL == t)
        return -1;
    for (int index = 0; index < num_cells; index++)
    {
        t[index] = value;
    }
    return 0;
}

int init_table_v2(int num_cells, double t[num_cells], const double value)
{
    if (NULL == t)
        return -1;
    for (int index = 0; index < num_cells; index++)
    {
        t[index] = value;
    }
    return 0;
}

int display_grades(double t[], int num_cells)
{
    if (NULL == t)
        return -1;
    // display the grades values (%4.2lf) ex: Grade n°1 = 3.15
    for (int index = 0; index < num_cells; index++)
    {
        printf("Grade n°%d: %4.2lf\n", index + 1, t[index]);
    }
    return 0;
}

int main(void)
{
    double grades[NUM_STUDENTS];                       // 4 cells, [0]...[3]
    for (int index = 0; index < NUM_STUDENTS; index++) // index : 0, 1, 2, 3
    {
        printf("Grade n°%d: ", index + 1);
        scanf("%lf", &grades[index]);
    }

    // display the grades values (%4.2lf) ex: Grade n°1 = 3.15
    for (int index = 0; index < NUM_STUDENTS; index++)
    {
        printf("Grade n°%d: %4.2lf\n", index + 1, grades[index]);
    }

    // display the address of grades cells
    for (int index = 0; index < NUM_STUDENTS; index++)
    {
        printf("address of grades[%d]: %p\n", index, &grades[index]);
    }
    printf("address of grades: %p\n", grades);

    init_table(grades, NUM_STUDENTS, 1.);
    init_table_v2(NUM_STUDENTS, grades, 1.);
    display_grades(grades, NUM_STUDENTS);
    return 0;
}
