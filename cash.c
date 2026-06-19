#include <cs50.h>
#include <stdio.h>

int main()
{
    int debt = get_int("Change owed: ");
    int coin = 0;

    while (debt < 0)
        debt = get_int("Change owed: ");

    while (debt != 0)
    {
        if (debt >= 25)
        {
            coin = coin + (debt / 25);
            debt = debt % 25;
        }
        else if (debt < 25 && debt >= 10)
        {
            coin = coin + (debt / 10);
            debt = debt % 10;
        }
        else if (debt < 10 && debt >= 5)
        {
            coin = coin + (debt / 5);
            debt = debt % 5;
        }
        else
        {
            coin = coin + debt;
            debt = 0;
        }
    }

    printf("%d\n", coin);

    return 0;
}
