#include <stdio.h>
#include <string.h>

#define MAX_SIZE 4096

int main(void)
{
    // printf("Il fait beau et chaud\n");
    // fprintf(stdout, "Il fait beau et chaud\n");
    // fprintf(stderr, "No error 😊\n");

    char s[MAX_SIZE];
    char *r = NULL;
    do
    {
        r = fgets(s, MAX_SIZE, stdin);
        //size_t l = strlen(s);
        //s[l - 1] = s[l - 1] == '\n' ? '\0' : s[l - 1];
        s[strcspn(s,"\n")]='\0';
        printf("r=%p\n", r);
        printf("s=[%s]\n", s);
    } while (r != NULL);

    return 0;
}
