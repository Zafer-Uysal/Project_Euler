// Project Euler – Problem 22
// Title: Names Scores
// Link: https://projecteuler.net/problem=22
//
// Calculate name scores based on alphabetical values
// and their position in a sorted list.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAMES 6000
#define MAX_LINE  60000

int compare(const void *a, const void *b)
{
    return strcmp(*(const char **)a, *(const char **)b);
}

int name_score(const char *name)
{
    int sum = 0;
    for (int i = 0; name[i] != '\0'; i++)
        sum += name[i] - 'A' + 1;
    return sum;
}

int main(void)
{
    FILE *file = fopen("names.txt", "r");
    if (!file)
    {
        printf("Error opening file\n");
        return 1;
    }

    char line[MAX_LINE];
    fgets(line, sizeof(line), file);
    fclose(file);

    char *names[MAX_NAMES];
    int count = 0;

    char *token = strtok(line, ",");
    while (token)
    {
        token++;                         
        token[strlen(token) - 1] = '\0'; 

        names[count] = malloc(strlen(token) + 1);
        strcpy(names[count], token);
        count++;

        token = strtok(NULL, ",");
    }

    qsort(names, count, sizeof(char *), compare);

    long long total = 0;
    for (int i = 0; i < count; i++)
        total += (long long)(i + 1) * name_score(names[i]);

    printf("Result: %lld\n", total);

    for (int i = 0; i < count; i++)
        free(names[i]);

    return 0;
}
