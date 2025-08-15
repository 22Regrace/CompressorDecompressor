#pragma once
//
// FILE NAME: Compressor.c
// 
// AUTHOR: Riley Grace
//
// DATE CREATED: 3/6/24
// 
// DESCRIPTION: The compressor takes in data from the verts.txt file and takes the first 3 floats and compresses them into a specified amount of bits that is passed in through the command line. Our program then condenses these values to the correct
// number of bits and puts them into a bitstream file with header information. 

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define BITS_PER_BYTE 8
#define FLOATS_PER_LINE 3
#define BITSTREAMFILE_NAME "../BitStreamFile.bin"
#define INPUTFILE_NAME "../verts.txt"
#define DEFAULT_BITS_CASE "8"

/// <summary>
/// This function finds the ending address to terminate the loop at. This finds the end of the file, then keeps going backwards until it hits a new line. This way the while loop will iterate the right way and will
/// correctly stop the while loop one line short, so the seek colon will correctly find the last values and not infinitly run.
/// </summary>
/// <param name="uncompressedDataFile, the file that the compressor is reading the inital values from."></param>
/// <param name="totalAmountValuesStored, a temporary value that is used to get the amount of rows in the function"></param>
/// <returns>finalDataAddress to terminate the while loop</returns>
long int findAmountRows(uncompressedDataFile, totalAmountValuesStored);
