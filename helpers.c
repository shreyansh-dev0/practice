#include "helpers.h"
#include <math.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    int sum = 0;
    int avg = 0;

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            sum = image[i][j].rgbtBlue + image[i][j].rgbtGreen + image[i][j].rgbtRed;
            avg = round(sum / 3.0);
            image[i][j].rgbtBlue = avg;
            image[i][j].rgbtGreen = avg;
            image[i][j].rgbtRed = avg;
        }
    }
    return;
}

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    int blue = 0, green = 0, red = 0;
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            blue = round((.272 * image[i][j].rgbtRed) + (.534 * image[i][j].rgbtGreen) +
                         (.131 * image[i][j].rgbtBlue));
            green = round((.349 * image[i][j].rgbtRed) + (.686 * image[i][j].rgbtGreen) +
                          (.168 * image[i][j].rgbtBlue));
            red = round((.393 * image[i][j].rgbtRed) + (.769 * image[i][j].rgbtGreen) +
                        (.189 * image[i][j].rgbtBlue));

            if (blue > 255)
                blue = 255;

            if (green > 255)
                green = 255;

            if (red > 255)
                red = 255;

            image[i][j] = (RGBTRIPLE){blue, green, red};
        }
    }

    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    int temp = 0;
    float half = width / 2.0;

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < half; j++)
        {
            temp = image[i][j].rgbtBlue;
            image[i][j].rgbtBlue = image[i][width - 1 - j].rgbtBlue;
            image[i][width - 1 - j].rgbtBlue = temp;

            temp = image[i][j].rgbtGreen;
            image[i][j].rgbtGreen = image[i][width - 1 - j].rgbtGreen;
            image[i][width - 1 - j].rgbtGreen = temp;

            temp = image[i][j].rgbtRed;
            image[i][j].rgbtRed = image[i][width - 1 - j].rgbtRed;
            image[i][width - 1 - j].rgbtRed = temp;
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE copy[height][width];

    for(int i = 0; i<height;i++)
    {
        for(int j =0 ; j<width; j++)
        {
            copy[i][j]=image[i][j];
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            if (i == 0)
            {
                if (j == 0)
                {
                    image[i][j] = (RGBTRIPLE){
                        round((copy[i][j].rgbtBlue + copy[i][j + 1].rgbtBlue +
                               copy[i + 1][j].rgbtBlue + copy[i + 1][j + 1].rgbtBlue) /
                              4.0),
                        round((copy[i][j].rgbtGreen + copy[i][j + 1].rgbtGreen +
                               copy[i + 1][j].rgbtGreen + copy[i + 1][j + 1].rgbtGreen) /
                              4.0),
                        round((copy[i][j].rgbtRed + copy[i][j + 1].rgbtRed +
                               copy[i + 1][j].rgbtRed + copy[i + 1][j + 1].rgbtRed) /
                              4.0)};
                }
                else if (j == (width - 1))
                {
                    image[i][j] = (RGBTRIPLE){
                        round((copy[i][j].rgbtBlue + copy[i][j - 1].rgbtBlue +
                               copy[i + 1][j].rgbtBlue + copy[i + 1][j - 1].rgbtBlue) /
                              4.0),
                        round((copy[i][j].rgbtGreen + copy[i][j - 1].rgbtGreen +
                               copy[i + 1][j].rgbtGreen + copy[i + 1][j - 1].rgbtGreen) /
                              4.0),
                        round((copy[i][j].rgbtRed + copy[i][j - 1].rgbtRed +
                               copy[i + 1][j].rgbtRed + copy[i + 1][j - 1].rgbtRed) /
                              4.0)};
                }
                else
                {
                    image[i][j] = (RGBTRIPLE){
                        round((copy[i][j].rgbtBlue + copy[i][j - 1].rgbtBlue +
                               copy[i][j + 1].rgbtBlue + copy[i + 1][j].rgbtBlue +
                               copy[i + 1][j - 1].rgbtBlue + copy[i + 1][j + 1].rgbtBlue) /
                              6.0),
                        round((copy[i][j].rgbtGreen + copy[i][j - 1].rgbtGreen +
                               copy[i][j + 1].rgbtGreen + copy[i + 1][j].rgbtGreen +
                               copy[i + 1][j - 1].rgbtGreen + copy[i + 1][j + 1].rgbtGreen) /
                              6.0),
                        round((copy[i][j].rgbtRed + copy[i][j - 1].rgbtRed +
                               copy[i][j + 1].rgbtRed + copy[i + 1][j].rgbtRed +
                               copy[i + 1][j - 1].rgbtRed + copy[i + 1][j + 1].rgbtRed) /
                              6.0)};
                }
            }
            else if (i == (height - 1))
            {
                if (j == 0)
                {
                    image[i][j] = (RGBTRIPLE){
                        round((copy[i][j].rgbtBlue + copy[i][j + 1].rgbtBlue +
                               copy[i - 1][j].rgbtBlue + copy[i - 1][j + 1].rgbtBlue) /
                              4.0),
                        round((copy[i][j].rgbtGreen + copy[i][j + 1].rgbtGreen +
                               copy[i - 1][j].rgbtGreen + copy[i - 1][j + 1].rgbtGreen) /
                              4.0),
                        round((copy[i][j].rgbtRed + copy[i][j + 1].rgbtRed +
                               copy[i - 1][j].rgbtRed + copy[i - 1][j + 1].rgbtRed) /
                              4.0)};
                }
                else if (j == (width - 1))
                {
                    image[i][j] = (RGBTRIPLE){
                        round((copy[i][j].rgbtBlue + copy[i][j - 1].rgbtBlue +
                               copy[i - 1][j].rgbtBlue + copy[i - 1][j - 1].rgbtBlue) /
                              4.0),
                        round((copy[i][j].rgbtGreen + copy[i][j - 1].rgbtGreen +
                               copy[i - 1][j].rgbtGreen + copy[i - 1][j - 1].rgbtGreen) /
                              4.0),
                        round((copy[i][j].rgbtRed + copy[i][j - 1].rgbtRed +
                               copy[i - 1][j].rgbtRed + copy[i - 1][j - 1].rgbtRed) /
                              4.0)};
                }
                else
                {
                    image[i][j] = (RGBTRIPLE){
                        round((copy[i][j].rgbtBlue + copy[i][j - 1].rgbtBlue +
                               copy[i][j + 1].rgbtBlue + copy[i - 1][j].rgbtBlue +
                               copy[i - 1][j - 1].rgbtBlue + copy[i - 1][j + 1].rgbtBlue) /
                              6.0),
                        round((copy[i][j].rgbtGreen + copy[i][j - 1].rgbtGreen +
                               copy[i][j + 1].rgbtGreen + copy[i - 1][j].rgbtGreen +
                               copy[i - 1][j - 1].rgbtGreen + copy[i - 1][j + 1].rgbtGreen) /
                              6.0),
                        round((copy[i][j].rgbtRed + copy[i][j - 1].rgbtRed +
                               copy[i][j + 1].rgbtRed + copy[i - 1][j].rgbtRed +
                               copy[i - 1][j - 1].rgbtRed + copy[i - 1][j + 1].rgbtRed) /
                              6.0)};
                }
            }
            else
            {
                if (j == 0)
                {
                    image[i][j] = (RGBTRIPLE){
                        round((copy[i][j].rgbtBlue + copy[i - 1][j].rgbtBlue +
                               copy[i + 1][j].rgbtBlue + copy[i - 1][j + 1].rgbtBlue +
                               copy[i][j + 1].rgbtBlue + copy[i + 1][j + 1].rgbtBlue) /
                              6.0),
                        round((copy[i][j].rgbtGreen + copy[i - 1][j].rgbtGreen +
                               copy[i + 1][j].rgbtGreen + copy[i - 1][j + 1].rgbtGreen +
                               copy[i][j + 1].rgbtGreen + copy[i + 1][j + 1].rgbtGreen) /
                              6.0),
                        round((copy[i][j].rgbtRed + copy[i - 1][j].rgbtRed +
                               copy[i + 1][j].rgbtRed + copy[i - 1][j + 1].rgbtRed +
                               copy[i][j + 1].rgbtRed + copy[i + 1][j + 1].rgbtRed) /
                              6.0)};
                }
                else if (j == (width - 1))
                {
                    image[i][j] = (RGBTRIPLE){
                        round((copy[i][j].rgbtBlue + copy[i - 1][j].rgbtBlue +
                               copy[i + 1][j].rgbtBlue + copy[i - 1][j - 1].rgbtBlue +
                               copy[i][j - 1].rgbtBlue + copy[i + 1][j - 1].rgbtBlue) /
                              6.0),
                        round((copy[i][j].rgbtGreen + copy[i - 1][j].rgbtGreen +
                               copy[i + 1][j].rgbtGreen + copy[i - 1][j - 1].rgbtGreen +
                               copy[i][j - 1].rgbtGreen + copy[i + 1][j - 1].rgbtGreen) /
                              6.0),
                        round((copy[i][j].rgbtRed + copy[i - 1][j].rgbtRed +
                               copy[i + 1][j].rgbtRed + copy[i - 1][j - 1].rgbtRed +
                               copy[i][j - 1].rgbtRed + copy[i + 1][j - 1].rgbtRed) /
                              6.0)};
                }
                else
                {
                    image[i][j] = (RGBTRIPLE){
                        round((copy[i][j].rgbtBlue + copy[i - 1][j].rgbtBlue +
                               copy[i + 1][j].rgbtBlue + copy[i - 1][j - 1].rgbtBlue +
                               copy[i][j - 1].rgbtBlue + copy[i + 1][j - 1].rgbtBlue +
                               copy[i + 1][j + 1].rgbtBlue + copy[i][j + 1].rgbtBlue +
                               copy[i - 1][j + 1].rgbtBlue) /
                              9.0),
                        round((copy[i][j].rgbtGreen + copy[i - 1][j].rgbtGreen +
                               copy[i + 1][j].rgbtGreen + copy[i - 1][j - 1].rgbtGreen +
                               copy[i][j - 1].rgbtGreen + copy[i + 1][j - 1].rgbtGreen +
                               copy[i + 1][j + 1].rgbtGreen + copy[i][j + 1].rgbtGreen +
                               copy[i - 1][j + 1].rgbtGreen) /
                              9.0),
                        round((copy[i][j].rgbtRed + copy[i - 1][j].rgbtRed +
                               copy[i + 1][j].rgbtRed + copy[i - 1][j - 1].rgbtRed +
                               copy[i][j - 1].rgbtRed + copy[i + 1][j - 1].rgbtRed +
                               copy[i + 1][j + 1].rgbtRed + copy[i][j + 1].rgbtRed +
                               copy[i - 1][j + 1].rgbtRed) /
                              9.0)};
                }
            }
        }
    }
    return;
}
