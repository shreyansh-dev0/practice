#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>

int main()
{
    int index;
    int letters = 0;
    int spaces = 0;
    int sentences = 0;
    string text = get_string("Text: ");
    int i = 0;

    while (text[i] != '\0')
    {
        if (isalpha(text[i]))
            letters++;
        else if (isblank(text[i]))
            spaces++;
        else if (text[i] == '!' || text[i] == '?' || text[i] == '.')
            sentences++;

        i++;
    }

    float words = spaces + 1;

    float l = (letters / words) * 100;   // average number of letters per 100 words in the text.
    float s = (sentences / words) * 100; // average number of sentences per 100 words in the text.

    index = round(0.0588 * l - 0.296 * s - 15.8);

    if (index > 16)
        printf("Grade 16+\n");
    else if (index < 1)
        printf("Before Grade 1\n");
    else
        printf("Grade %d\n", index);

    return 0;
}
