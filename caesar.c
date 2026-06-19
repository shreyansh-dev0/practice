#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, string argv[])
{

    if (argc == 2)
    {
        int len_argv = strlen(argv[1]);

        for (int i = 0; i < len_argv; i++)
        {
            if (isalnum(argv[1][i]))
            {
                if (!isalpha(argv[1][i]))
                    continue;
                else
                {
                    printf("Usage: ./caesar key\n");
                    return 1;
                }
            }
            else
            {
                printf("Usage: ./caesar key\n");
                return 1;
            }
        }
        string text = get_string("plaintext:  ");

        int i = 0;
        while (text[i] != '\0')
        {
            if (isupper(text[i]))
                text[i] = (((text[i] + atoi(argv[1])) % 65) % 26) + 65;
            else if (islower(text[i]))
                text[i] = (((text[i] + atoi(argv[1])) % 97) % 26) + 97;

            i++;
        }
        printf("ciphertext: %s\n", text);
        return 0;
    }
    else
    {
        printf("Usage: ./caesar key\n");
        return 1;
    }
}
