#include <stdio.h>

#define NUM_STUDENTS 4

// void display_grades(int num_elem, double *grades)
// {
//     // grades[0]
// }

// void display_grades(int num_elem, double grades[])
// {
//     // grades[0]
// }

void init_grades(int num_elem, double grades[num_elem], double default_value)
{
    for (int index = 0; index < num_elem; index++)
    {
        grades[index]=default_value;
    }
}

void display_grades(int num_elem, double grades[num_elem])
{
    printf("[display_grades] grades=%p\n", grades);
    // grades : vla = variable length array
    for (int index = 0; index < num_elem; index++)
    {
        printf("Grade n°%d: %4.2lf\n", index + 1, grades[index]);
    }
}

int main(void)
{
    double grades[NUM_STUDENTS];
    
    init_grades(NUM_STUDENTS, grades, 1.0);

    display_grades(NUM_STUDENTS, grades);

    return 0;
}
