#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define RESET "\033[0m"
#define BOLD "\033[1m"
#define CYAN "\033[36m"
#define GREEN "\033[32m"
#define RED "\033[31m"

void print_tldr(FILE *fp)
{
    int ch;
    int at_line_start = 1;
    int in_command = 0;
    int in_placeholder = 0;

    while ((ch = fgetc(fp)) != EOF)
    {
        if (at_line_start && !in_command)
        {
            if (ch == '#')
            {
                printf(BOLD CYAN);
                at_line_start = 0;
                int next = fgetc(fp);
                if (next != ' ')
                {
                    putchar(ch);
                    if (next != EOF)
                        ungetc(next, fp);
                }
                continue;
            }
            if (ch == '>')
            {
                at_line_start = 0;
                int next = fgetc(fp);
                if (next != ' ')
                {
                    putchar(ch);
                    if (next != EOF)
                        ungetc(next, fp);
                }
                continue;
            }
            if (ch == '-')
            {
                printf(BOLD);
                at_line_start = 0;
                int next = fgetc(fp);
                if (next != ' ')
                {
                    putchar(ch);
                    if (next != EOF)
                        ungetc(next, fp);
                }
                continue;
            }
            if (ch == '`')
            {
                in_command = 1;
                printf(GREEN);
                at_line_start = 0;
                continue;
            }
            at_line_start = 0;
        }

        if (in_command)
        {
            if (ch == '`')
            {
                if (in_placeholder)
                {
                    printf(RESET GREEN);
                    in_placeholder = 0;
                }
                printf(RESET);
                in_command = 0;
                continue;
            }
            if (!in_placeholder && ch == '{')
            {
                int next = fgetc(fp);
                if (next == '{')
                {
                    in_placeholder = 1;
                    printf(RED);
                    continue;
                }
                putchar(ch);
                if (next != EOF)
                    ungetc(next, fp);
                continue;
            }
            if (in_placeholder && ch == '}')
            {
                int next = fgetc(fp);
                if (next == '}')
                {
                    in_placeholder = 0;
                    printf(RESET GREEN);
                    continue;
                }
                putchar(ch);
                if (next != EOF)
                    ungetc(next, fp);
                continue;
            }
            putchar(ch);
            continue;
        }

        putchar(ch);
        if (ch == '\n')
        {
            printf(RESET);
            at_line_start = 1;
        }
    }
    printf(RESET);
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(stderr, "Usage: %s <command>\n", argv[0]);
        return 1;
    }
    char file[PATH_MAX];
    snprintf(file, sizeof(file), "/home/USERNAME/Projects/teeldeer-c-client/linux/%s.md", argv[1]);
    FILE *fp;
    fp = fopen(file, "r");
    if (!fp)
    {
        snprintf(file, sizeof(file), "/home/USERNAME/Projects/teeldeer-c-client/common/%s.md", argv[1]);
        fp = fopen(file, "r");
    }

    if (!fp)
    {
        perror("command not found");
        return 1;
    }
    print_tldr(fp);
    fclose(fp);
    return 0;
}
