#include <stdio.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>

double randomness(int n);
static double run_penalty(int t);
double conseq(const char a[], int n);
double sequence(const char a[], int n);

double randomness(int n)
{
    return n * log2(95);
}

/* A run of t identical characters is worth at most one character plus log2(t).
   Short runs keep the original log2(t * 95) penalty. */
static double run_penalty(int t)
{
    double original = log2(t * 95);
    double excess = (t - 1) * log2(95) - log2(t);

    return excess > original ? excess : original;
}

double conseq(const char a[], int n)
{
    int t = 1;
    double h1 = 0.0;

    for (int i = 0; i < n - 1; i++)
    {
        if (a[i] == a[i + 1])
        {
            t++;
        }
        else
        {
            if (t > 1)
            {
                h1 += run_penalty(t);
            }
            t = 1;
        }
    }

    if (t > 1)
    {
        h1 += run_penalty(t);
    }

    return h1;
}

double sequence(const char a[], int n)
{
    double h2 = 0.0;
    int i = 0;

    while (i < n - 2)
    {
        int diff1 = (unsigned char)a[i + 1] - (unsigned char)a[i];
        int diff2 = (unsigned char)a[i + 2] - (unsigned char)a[i + 1];

        if (diff1 == diff2 && diff1 != 0)
        {
            int length = 3;
            int c = i + 2;

            while (c < n - 1 &&
                   (unsigned char)a[c + 1] - (unsigned char)a[c] == diff1)
            {
                length++;
                c++;
            }

            h2 += log2(95 * length * 2);
            i = c - 1;
        }
        else
        {
            i++;
        }
    }

    return h2;
}

/* Keeps a double-clicked console window open until the user presses Enter. */
static void pause_before_exit(void)
{
    int ch;

    printf("Press Enter to exit...");
    fflush(stdout);

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

int main(void)
{
    char pass[100];
    int ch;
    int i = 0;
    int too_long = 0;

    printf("Enter a TEST password (it will be visible): ");
    fflush(stdout);

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        if (ch == '\r')
        {
            continue;
        }

        if (i < 99)
        {
            pass[i++] = (char)ch;
        }
        else
        {
            too_long = 1;
        }
    }

    if (ferror(stdin))
    {
        fputs("Error reading password.\n", stderr);
        return EXIT_FAILURE;
    }

    pass[i] = '\0';

    if (too_long)
    {
        printf("Note: only the first 99 characters were checked.\n");
    }

    int length = (int)strlen(pass);
    double entropy = randomness(length);
    double repeated_penalty = conseq(pass, length);
    double sequence_penalty = sequence(pass, length);
    double strength = entropy - (repeated_penalty + sequence_penalty);

    if (strength <= 60.0)
    {
        printf("WEAK PASSWORD\n");
    }
    else if (strength <= 80.0)
    {
        printf("MODERATE PASSWORD\n");
    }
    else
    {
        printf("STRONG PASSWORD\n");
    }

    pause_before_exit();

    return EXIT_SUCCESS;
}
