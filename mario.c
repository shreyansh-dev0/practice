#include <cs50.h>
#include <stdio.h>

int main()
{
    int height;
label:
    height = get_int("Enter the height : ");
    if (height <= 0 || height > 8)
    {
        goto label;
    }
    else
    {
        for (int i = 0; i < height; i++)
        {
            for (int j = (height - 1 - i); j > 0; j--)
            {
                printf(" ");
            }
            for (int k = 0; k <= i; k++)
            {
                printf("#");
            }
            printf("  ");
            for (int m = 0; m <= i; m++)
            {
                printf("#");
            }
            printf("\n");
        }
    }

    return 0;
}
