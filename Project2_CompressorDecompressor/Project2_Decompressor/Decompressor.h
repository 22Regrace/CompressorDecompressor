#pragma once
//
// FILE NAME: Decompressor.c
// 
// AUTHOR: Riley Grace
//
// DATE CREATED: 3/11/24
// 
// DESCRIPTION: This program takes in the bitstream file from the compressor and decompresses the data and compares it against the inital values to find the accurate rmse value which is then output to the console as a percentage.
//
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define HEADER_LENGTH_BYTES 16
#define BITS_PER_BYTE 8
#define FLOATS_PER_LINE 3
#define BITSTREAMFILE_NAME "../BitStreamFile.bin"
#define INPUTFILE_NAME "../verts.txt"

/// <summary>
/// This function takes in the uncompressed data array and then compares all the data from the uncompressed data array to the file's values and calulates the rmse value.
/// </summary>
/// <param name="uncompressedDataArray, the array of the data that has been uncompressed from the bitstream file"></param>
/// <param name="totalAmountValuesStored, the total amount of values in the list that needs to be iterated through"></param>
/// <returns> the rmse value as a decimal</returns>
float calulateRMSE(float* uncompressedDataArray, int totalAmountValuesStored);
