#include <cs50.h>
#include <math.h>
#include <stdio.h>

int checksum(long);

int main()
{

    long num = get_long("Number: ");
    long temp = num;
    int digit_0, digit_1, num_len = 0;

    while (temp != 0)
    {
        temp = temp / 10;
        num_len++;
    }

    temp = num;

    while (temp / 10 != 0)
    {
        digit_0 = temp % 10;
        temp = temp / 10;
        digit_1 = temp % 10;
    }

    if (checksum(num))
    {
        if (num_len == 13)
        {
            if (digit_1 == 4)
                printf("VISA\n");
            else
                printf("INVALID\n");
        }
        else if (num_len == 15)
        {
            if (((digit_1 * 10) + digit_0) == 34 || ((digit_1 * 10) + digit_0) == 37)
                printf("AMEX\n");
            else
                printf("INVALID\n");
        }
        else if (num_len == 16)
        {
            if (((digit_1 * 10) + digit_0) == 51 || ((digit_1 * 10) + digit_0) == 52 ||
                ((digit_1 * 10) + digit_0) == 53 || ((digit_1 * 10) + digit_0) == 54 ||
                ((digit_1 * 10) + digit_0) == 55)
                printf("MASTERCARD\n");
            else if (digit_1 == 4)
                printf("VISA\n");
            else
                printf("INVALID\n");
        }
        else
            printf("INVALID\n");
    }
    else
        printf("INVALID\n");

    return 0;
}

int checksum(long num)
{

    int sum = 0;
    while (num != 0)
    {
        sum = sum + ((num % 100) % 10) +
              (((((num % 100) / 10) * 2) / 10) == 0
                   ? (((num % 100) / 10) * 2)
                   : (((((num % 100) / 10) * 2) / 10) + ((((num % 100) / 10) * 2) % 10)));
        num = num / 100;
    }

    if (sum % 10 == 0)
        return 1;
    else
        return 0;
}
