#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main()
{
    int points[26] = {1, 3, 3, 2,  1, 4, 2, 4, 1, 8, 5, 1, 3,
                      1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10};
    string word_1 = get_string("Player 1: ");
    string word_2 = get_string("Player 2: ");
    int score_2 = 0, score_1 = 0;

    for (int i = 0; word_1[i] != '\0'; i++)
    {
        if ((word_1[i] >= 65 && word_1[i] <= 90) || (word_1[i] >= 97 && word_1[i] <= 122))
        {
            score_1 += points[toupper(word_1[i]) - 65];
        }
        else
            continue;
    }

    for (int j = 0; word_2[j] != '\0'; j++)
    {
        if ((word_2[j] >= 65 && word_2[j] <= 90) || (word_2[j] >= 97 && word_2[j] <= 122))
        {
            score_2 += points[toupper(word_2[j]) - 65];
        }
    }

    if (score_1 > score_2)
        printf("Player 1 wins!\n");
    else if (score_1 < score_2)
        printf("Player 2 wins!\n");
    else
        printf("Tie!\n");

    return 0;
}
