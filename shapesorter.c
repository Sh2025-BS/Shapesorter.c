//
// shapesorter.c - alternative version
// Loads, analyses / modifies and saves a PGM file
// Written by Brandon Shumba - last updated 01-12-25
//
// To compile shapesorter:
//
//     gcc -o shapesorter.exe shapesorter.c
//
// Input and output filenames should be specified
// as command line arguments. For example,
//
//     shapesorter.exe image001.pgm modified.pgm
//
// If no output file is specified, the default "output.pgm".
//
 
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <stdint.h>


  
// 2D pixel array, like a spreadsheet with 640 rows & 400 columns
int p[400][640];
  
// Other image properties - width, height, white value
int w, h, maxval;

// function prototypes
void rectangle(int left, int top, int width, int height, int colour);
void circle(int cx, int cy, int r, int colour);
void line(int x1, int y1, int x2, int y2, int line_width, int colour);

int main(int argc, char *argv[])
{
    // Variables
    FILE *f;
    char line[200];
    int x, y;
      
    ///////////////////////////////////////////////
    /// LOAD PIXEL DATA FROM FILE INTO 2D ARRAY ///
    ///////////////////////////////////////////////
     
    // Check whether an input filename was provided
    // as a command line argument
    if (argc < 2)
    {
        printf("Error: No input file specified\n");
        return 1;
    }
     
    // Open input image file
    printf("Opening input file\n"); 
    f = fopen(argv[1], "r");
    if (f == NULL)
    {
        printf("Error: Invalid input file specified\n");
        return 2;
    }
      
    // Read 4 header lines.
    // The first two lines are simply ignored.
    // The next two lines contain the width,
    // height and maximum pixel value (white).
    printf("Reading file header info\n");
    fscanf(f, "%[^\n]\n", line);
    fscanf(f, "%[^\n]\n", line);
    fscanf(f, "%d %d\n", &w, &h);
    fscanf(f, "%d\n", &maxval);
      
    // Read pixel data into 2-D array
    printf("Reading pixel data from file\n");
    for (y = 0 ; y < h ; ++y)
    {
        for (x = 0 ; x < w ; ++x)
        {
            fscanf(f, "%d", &p[y][x]);
        }
    }
      
    // Close input file
    printf("Closing input file\n");
    fclose(f);
      
    //////////////////////////////////////
    /// MODIFY ALL PIXELS IN THE IMAGE ///
    //////////////////////////////////////
      
    // Modify all pixel values one at a time
    int dark_pixel_count = 0;
    printf("Analysing pixel data\n");
    int light_pixel_count = 0;
    for (y = 0 ; y < h ; ++y)
    {
        for (x = 0 ; x < w ; ++x)
        {
            // Count the dark pixels
            if (p[y][x] < 128) dark_pixel_count++;     
			{
				if (p[y][x] > 128) light_pixel_count++;
			}	
        }
    }
    printf("%d dark pixels found\n", dark_pixel_count);
    printf("%d light pixels found\n", light_pixel_count); 
    
	//////////////////////////////
    ///   Identify Shapes      ///
    //////////////////////////////
      
	int sum_x = 0, sum_y = 0, count = 0;

	for ( y = 0; y < h; y++ )              // Loop of all rows of the image
	{
		for ( x = 0; x < w; x++ )          // Loop of all the colums of the image
		{
			if ( p[y][x] < 128 )           // Check if the pixel is part of a dark blob
			{
				sum_x += x;
				sum_y += y;
				count++;
			}
		}
	}

	if (count == 0)
	{
    printf(" Error: blob not detected \n");
    return 3;
	}

	int cx = sum_x / count;
	int cy = sum_y / count;
	
	if (p[cy][cx] >128 )
	{
		printf("\nring\n");
	}
	else
	{
		printf("\nsolid\n");
	}
	
	{

    // Open a PGM file and write file header
    FILE *f;
    f = fopen("modified.pgm", "w");
    fprintf(f, "P2\n");
    fprintf(f, "%d %d\n", w, h);
    fprintf(f, "255\n");


    // Write pixel values into a PGM image file
    for (y = 0 ; y < h ; ++y)
    {
        for (x = 0 ; x < w ; ++x)
        {
            fprintf(f, "%d ", p[w][h]);
        }
        fprintf(f, "\n");
    }
	// Draw some rectangles and lines
    rectangle(10, 20, 40, 60, 100);
    rectangle(200, 80, 30, 90, 255);
    line(320, 40, 450, 300, 10, 200);
    line(320, 40, 540, 100, 10, 200);
    circle(100, 400, 20, 50);
	
    // Close PGM file
    fclose(f);

	
    return 0;

}

// define a function that draws a circle of radius r centred at (cx,cy)
void circle(int cx, int cy, int r, int colour)
{
    //int x, y; // local variables in the rectangle function

    // Set some pixels values
    for (y=cy-r ; y<cy+r ; ++y)
    {
        for (x=cx-r ; x<cx+r ; ++x)
        {
            if ((x-cx)*(x-cx) + (y-cy)*(y-cy) < r*r) pixels[y][x] = colour;
        }
    }
}

// define a function that draws a line of width line_width from (x1,y1) to (x2,y2)
void line(int x1, int y1, int x2, int y2, int line_width, int colour)
{
    int x, y; // local variables in the rectangle function

    double t, dt;

    dt = abs(x2-x1) > abs(y2-y1) ? 1.0/abs(x2-x1) : 1.0/abs(y2-y1);

    // Set some pixels values
    for (t=0 ; t<1.0 ; t+=dt)
    {
        x = x1 + t*(x2-x1);
        y = y1 + t*(y2-y1);
        circle(x, y, line_width, colour);
    }
}

// define a function that draws a rectangle
void rectangle(int left, int top, int width, int height, int colour)
{
    int x, y; // local variables in the rectangle function

    // Set some pixels values
    for (y=top ; y<top+height ; ++y)
    {
        for (x=left ; x<left+width ; ++x)
        {
            pixels[y][x] = 255;
        }
    }
}
    // open output file
    printf("Opening output file\n");
    if (argc > 2)
    {
        f = fopen(argv[2], "w");
    }
    else
    {
        f = fopen("output.pgm", "w");
    }
     
    if (f == NULL)
    {
        printf("Error: Failed to open output file\n");
        return 3;
    }
      
    // Print header info into file
    printf("Printing file header to file\n");
    fprintf(f, "P2\n# My PGM file\n%d %d\n%d\n", w, h, maxval);
 
    // Print pixel data into file
    printf("Printing pixel data to file\n");
    for (y = 0 ; y < h ; ++y)
    {
        for (x = 0 ; x < w ; ++x)
        {
            fprintf(f, "%3d ", p[y][x]);
        }
        fprintf(f, "\n");
    }
      
    // Close file
    printf("Closing output file\n");
    fclose(f);
      
    // exit normally
    return 0;
}