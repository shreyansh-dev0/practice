#include <cs50.h>
#include <stdio.h>
int main()
{
    string input = get_string("What's your name? ");
    printf("Hello, %s\n", input);
    return 0;
}
