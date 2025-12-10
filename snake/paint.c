#include "paint.h"
#include <math.h>
#include <stdio.h>


void image_print(int I[NROWS][NCOLS])
{
    for(int row = 0; row < NROWS; ++row) {
        for(int col = 0; col < NCOLS; ++col) {
            printf("%c", I[row][col]);
        }
        printf("\n");
    }
}


void image_init(int I[NROWS][NCOLS], symbols_t symbol)
{
    // Here you should set all values of I to symbol
    // A double for-loop will do the job
    for(int row = 0; row < NROWS; row++) {
        for(int col = 0; col < NCOLS; col++) {
            I[row][col] = symbol;
        }
    }
}


void add_point(int I[NROWS][NCOLS], symbols_t symbol, int col, int row)
{
    // Here you shall only set I[row][col], but only if col and row
    // have valid values for setting I.
    // You should then use add_point to set I's values in the other functions
    // to make sure that the points are valid in the other functions as well
    if(row >= 0 && col >= 0 && row < NROWS && col < NCOLS) {
        I[row][col] = symbol;
    }
}


void add_line_hori(int I[NROWS][NCOLS], symbols_t symbol, int col0, int row0, int length)
{
    int l = col0 + length;


    for(int i = col0; i < l; i++) {
        add_point(I, symbol, i, row0);
    }
}


void add_line_vert(int I[NROWS][NCOLS], symbols_t symbol, int col0, int row0, int length)
{
    int l = row0 + length;


    for(int i = row0; i < l; i++) {
        add_point(I, symbol, col0, i);
    }
}


void add_rectangle(int I[NROWS][NCOLS], symbols_t symbol, int col0, int row0, int lcol, int lrow)
{
    add_line_hori(I, symbol, col0, row0, lcol); // L: top left to top right
    add_line_hori(I, symbol, col0, row0 + lrow - 1, lcol); // L: bottom left to bottom right


    add_line_vert(I, symbol, col0, row0, lrow); // L: bottom left to top left
    add_line_vert(I, symbol, col0 + lcol - 1, row0, lrow); // L: bottom right to top right
}


void add_points(int I[NROWS][NCOLS], symbols_t symbol, int cols[], int rows[], int n)
{
    for(int i = 0; i < n; i++) {
        int col = cols[i];
        int row = rows[i];


        add_point(I, symbol, col, row);
    }
}


void add_line_up(int I[NROWS][NCOLS], symbols_t symbol, int col0, int row0, int length) // L: left roof
{
    // Add your code here
    for(int i = row0; i > row0 - length; i--) {
        add_point(I, symbol, col0, i);
        col0 += 1;
    }
}


void add_line_down(int I[NROWS][NCOLS], symbols_t symbol, int col0, int row0, int length) // L: right roof
{
    // Add your code here
    for(int i = row0; i < row0 + length; i++) {
        add_point(I, symbol, col0, i);
        col0 += 1;
    }
}


void add_circle(int I[NROWS][NCOLS], symbols_t symbol, int col0, int row0, double r)
{
    // Add your code here
    // Hint: The points you want to fill are inside a distance r from [row0,col0].
    // Make a double-loop to cover a rectangular area and use if to check if the
    // each position is inside the distance.
    for(int row = row0 -r; row <= row0 + r; row++) {
        for(int col = col0 - r; col <= col0 + r; col++) {
            double d_col = col - col0;
            double d_row = row - row0;


            if(d_col*d_col + d_row*d_row <= r*r) {
                add_point(I, symbol, col, row);
            }
        }
    }
}
