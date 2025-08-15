#include "Compressor.h" 

int main(int argc, char* argv[]) {

	FILE* uncompressedDataFile = NULL;
	fopen_s(&uncompressedDataFile, INPUTFILE_NAME, "r");											//Opens the input file and sets it equal to the uncompressedDataFile

	FILE* bitStreamFile = NULL;
	fopen_s(&bitStreamFile, BITSTREAMFILE_NAME, "wb");												//Opens the bitstream file which is the file we write to when our bitstream is created

	if (uncompressedDataFile == NULL) {
		printf_s("Error with the uncompressed data file in the compressor! Program terminated.");	//Displays an error message to the user
		return 1;																					//Returns 1 if there was an error opening the uncompressedDataFile
	}
	else if (bitStreamFile == NULL) {
		printf_s("Error with the bit stream file in the compressor! Program terminated.");			//Displays an error message to the user
		return 2;																					//Returns 2 if there was an error opening the bitStreamFile
	}

	int correctBitValueToStore = DEFAULT_BITS_CASE;													//The amount of bits passed into the command line by the user, if not arguments passed then it uses 16 bits

	if (argc == 1) {
		printf_s("There was no argument put into the command line. Assuming default case of %s bits.", DEFAULT_BITS_CASE);
	}
	else {
		if ((atoi(argv[1]) < 5) || (atoi(argv[1]) > 16)) {												//Makes sure that argc is in bounds
			printf_s("The inputs you passed into the command line are out of bounds.\nThis program was created to only take parameters 5-16 so assuming default case.\n");
			argv[1] = DEFAULT_BITS_CASE;																//Sets the argument to the default case if no bits are entered
		}
	}
	correctBitValueToStore = atoi(argv[1]);															//Gets the user input or default case and sets it to the correct bit value to store

	float currentVertValue;																			//The current float value that has been read from the uncompressed data file

	long int totalAmountValuesStored = 0;															//The total amount of values stored

	int numberRows = findAmountRows(uncompressedDataFile, totalAmountValuesStored);					//Finds the last line and gets the address at that line, and sets that value equal to the number of rows
	numberRows++;																					//Increments number of rows to account for the 0 index so loops will be accurate
	totalAmountValuesStored = (numberRows * FLOATS_PER_LINE);										//Updates the current amount of values stored by multiplying the amount of rows by the amount of nums per row

	float maxValue = 0;																				//The maximum value found within all of the floats of the file
	float minValue = 0;																				//The minimum value found within all of the floats of the file
	fscanf_s(uncompressedDataFile, "%*d: %f", &maxValue);											//Scans the first float to the max value as an inital value 
	minValue = maxValue;																			//Sets the first value equal to minValue as well
	rewind(uncompressedDataFile);																	//Rewinds the data file to the start


	float* baseDataArray = malloc((totalAmountValuesStored + 1) * sizeof(float));					//An array of the original values to and keep the values 
	int baseDataArrayIndex = 0;																		//Index for the baseDataArray
	if (baseDataArray == 0) {
		printf_s("Pointer is pointing to 0, terminating program.");
		return 4;																					//Return 4 is for if a pointer is incorrectly 0
	}

	for (int i = 0; i < numberRows; i++) {

		fscanf_s(uncompressedDataFile, "%*d: %f %f %f %*lf %*lf %*s %*lf %*lf %*lf\n", &baseDataArray[baseDataArrayIndex], &baseDataArray[baseDataArrayIndex + 1], &baseDataArray[baseDataArrayIndex + 2]);

		baseDataArrayIndex += FLOATS_PER_LINE;

	}

	//////////////////////////////////////////////////////////////////////Finding min and max values/////////////////////////////////////////////////////////////////////////
	for (int i = 0; i < totalAmountValuesStored; i++) {

			currentVertValue = baseDataArray[i];												//Sets the current vert value to the current value in the table			

			if (currentVertValue > maxValue) {
				maxValue = currentVertValue;
			}
			else if (currentVertValue < minValue) {
				minValue = currentVertValue;
			}

	}

	unsigned short int* compressedDataArray = malloc((totalAmountValuesStored+1) * sizeof(short int));	//Creates an array of shorts the length of the amount of values 
	int compressedDataArrayIndex = 0;																//The index for the compressed data array
	short int arrayValue = 0;
	if (compressedDataArray == 0) {
		printf_s("Pointer is pointing to 0 for the compressed data array, terminating program.");
		return 4;																					//Return 4 is for if a pointer is incorrectly 0
	}

	rewind(uncompressedDataFile);

	double maxBitValue = (pow(2, correctBitValueToStore) - 1);										//Finds the max value of the user entered amount of bits if every bit was 1

	short int bitmaskArray[17] = { 0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff, 0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff };

	int spaceLeftInArrayIndex = (sizeof(short int) * BITS_PER_BYTE);								//The current value of how many bits are left in the array index


	////////////////////////////////////////////////////////////////////////Printing header info/////////////////////////////////////////////////////////////////////////////

	fwrite(&correctBitValueToStore, sizeof(long int), 1, bitStreamFile);							//Prints how many bits each piece of data is into the compressed file in the first long of the compressed file

	fwrite(&totalAmountValuesStored, sizeof(long int), 1, bitStreamFile);							//Prints the total amount of values stored to the second long of the compressed file

	fwrite(&minValue, sizeof(float), 1, bitStreamFile);												//Prints the min value to the third long of the compressed file

	fwrite(&maxValue, sizeof(float), 1, bitStreamFile);												//Prints the max value to the fourth long of the compressed file


	/////////////////////////////////////////////////////////////////////////Compression Math/////////////////////////////////////////////////////////////////////////////
	for (int i = 0; i < totalAmountValuesStored; i++) {

		currentVertValue = baseDataArray[i];														//Sets the current vert value to the current value from the verts.txt file		

		currentVertValue = currentVertValue - minValue;												//Subtracts the minimum vert value from the current value

		currentVertValue = currentVertValue / maxValue;												//Divides the new current value by the maximum value to make the scale from 0-1

		currentVertValue = currentVertValue * (unsigned short int) maxBitValue;						//Multiplies by the amount of bytes passed into the command line by the user

		currentVertValue = roundf(currentVertValue);

		if (spaceLeftInArrayIndex < correctBitValueToStore) {										//Checks if there is space in the array for the new value

			arrayValue = (~bitmaskArray[spaceLeftInArrayIndex] & arrayValue) + (bitmaskArray[spaceLeftInArrayIndex] & (((short int)currentVertValue) >> (correctBitValueToStore - spaceLeftInArrayIndex)));

			compressedDataArray[compressedDataArrayIndex] = arrayValue;								//Puts the current vert value into the correct spot in the array

			spaceLeftInArrayIndex = spaceLeftInArrayIndex + (sizeof(short int) * BITS_PER_BYTE);	//The current value of how many bits are left in the array index

			compressedDataArrayIndex++;

		}

		arrayValue = (~bitmaskArray[correctBitValueToStore] & arrayValue) + (bitmaskArray[correctBitValueToStore] & ((short int)currentVertValue));

		spaceLeftInArrayIndex = spaceLeftInArrayIndex - correctBitValueToStore;

		if ((i + 1) == totalAmountValuesStored) {

			arrayValue = arrayValue << spaceLeftInArrayIndex;

		}
		else {

			arrayValue = arrayValue << (min(correctBitValueToStore, spaceLeftInArrayIndex));		//Moves the value in the array based upon how many bits of data is being shifted in

		}
		
	}

	compressedDataArray[compressedDataArrayIndex] = arrayValue;										//Stores the last chunk of memory into the array 
	compressedDataArrayIndex++;

	fwrite(compressedDataArray, sizeof(short), (compressedDataArrayIndex), bitStreamFile);			//This writes all the values from the buffer into the file

	free(baseDataArray);
	free(compressedDataArray);
	fclose(uncompressedDataFile);
	fclose(bitStreamFile);
	return 0;
}

long int findAmountRows(FILE* uncompressedDataFile, int totalAmountValuesStored) {

	fseek(uncompressedDataFile, 0, SEEK_END);														//Seeks the end of the file

	while (fgetc(uncompressedDataFile) != '\n') {													//Runs until the current value that is being read from the file is a new line character

		fseek(uncompressedDataFile, -2, SEEK_CUR);													//Brings the search back 2 values so the new char is 1 behind the value just scanned
	}

	fscanf_s(uncompressedDataFile, "\n%d: ", &totalAmountValuesStored);								//Gets the last id of the file (value of the last row)

	rewind(uncompressedDataFile);																	//Rewinds the file

	return totalAmountValuesStored;																	//Returns the amount of rows in the file
}
