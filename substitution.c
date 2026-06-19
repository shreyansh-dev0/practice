#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, string argv[])
{

    if (argc == 2)
    {
        if (strlen(argv[1]) == 26)
        {
            int arr[26] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                           0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

            for (int i = 0; i < 26; i++)
            {

                if (isalpha(argv[1][i]))
                {
                    argv[1][i] = toupper(argv[1][i]);
                    if (arr[argv[1][i] - 65] == 0)
                        arr[argv[1][i] - 65] = 1;
                    else
                    {
                        printf("Usage: ./substitution key\n");
                        return 1;
                    }
                }
                else
                {
                    printf("Usage: ./substitution key\n");
                    return 1;
                }
            }
            string text = get_string("plaintext:  ");

            int j = 0;
            while (text[j] != '\0')
            {
                if (isupper(text[j]))
                    text[j] = toupper(argv[1][text[j] - 65]);
                else if (islower(text[j]))
                    text[j] = tolower(argv[1][text[j] - 97]);

                j++;
            }
            printf("ciphertext: %s\n", text);
            return 0;
        }
        else
        {
            printf("Usage: ./substitution key\n");
            return 1;
        }
    }
    else
    {
        printf("Usage: ./substitution key\n");
        return 1;
    }
}
