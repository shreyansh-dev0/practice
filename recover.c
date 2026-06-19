#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int main(int argc, char *argv[])
{
    uint8_t block[512];

    if (argc == 2)
    {
        FILE *card = fopen("card.raw", "r");
        if(card!=NULL)
        {
            while(fread(&block, sizeof(uint8_t), 512, card))
            {
                if(block[0] == 0xff)
                {
                    if(block[1] == 0xd8)
                    {
                        if(block[2]==0xff)
                        {
                            if((block[3] & 0xf0) == 0xe0)
                            
                        }
                    }
                }
            }


        }
        else
        {
            printf("Card didn't open.\n");
            return 1;
        }

    }
    else
    {
        printf("Useage: ./recover FILE\n");
        return 1;
    }
}
