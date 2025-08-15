#include "Decompressor.h"

int main() {

	FILE* bitStreamFile = NULL;
	fopen_s(&bitStreamFile, BITSTREAMFILE_NAME, "rb");														//Opens the BitStreamFile.bin to read the data generated in the compressor

	if (bitStreamFile == NULL) {
		printf_s("Error with the bit stream file in the decompressor! Program terminated.");				//Displays an error message to the user
		return 1;																							//Returns 1 if there was an error opening the bitStreamFile
	}

	////////////////////////////////////////////////////////////////////////////READING IN THE HEADING DATA/////////////////////////////////////////////////////////////////////////////////////////

	long int compressionBitValue;																				//The amount of bits that each value has been compressed to
	long int totalAmountValuesStored;																			//The total amount of items that the compressed file has stored
	float minValue;																								//The minimum value of the compressed data set
	float maxValue;																								//The maximum value of the compressed data set

	fread_s(&compressionBitValue, sizeof(long int), sizeof(long int), 1, bitStreamFile);						//Reads the amount of bits from the first long from the compressed file

	fread_s(&totalAmountValuesStored, sizeof(long int), sizeof(long int), 1, bitStreamFile);					//Reads the total amount of values from the second long of the compressed file

	fread_s(&minValue, sizeof(float), sizeof(float), 1, bitStreamFile);											//Reads the min as a float from the compressed file

	fread_s(&maxValue, sizeof(float), sizeof(float), 1, bitStreamFile);											//Reads the max as a float from the compressed file

	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	fseek(bitStreamFile, 0, SEEK_END);
	int fileSize = ftell(bitStreamFile);
	rewind(bitStreamFile);

	unsigned short int* compressedDataArray = malloc(fileSize);													//The buffer for the compressed data array

	float* uncompressedDataArray = malloc(totalAmountValuesStored * sizeof(float));								//A data array of the values once they have been decompressed (stored as floats)
	if (uncompressedDataArray == 0) {
		printf_s("Error with the uncompressed data array. Program terminated.\n");								//Displays that the uncompressed data array had the issue
		return 2;																								//Returns 2 if program has array issue
	}	
	else if (compressedDataArray == 0) {
		printf_s("Error with reading the compressed data. Program terminated.\n");								//Displays that compressed data had the issue
		return 2;																								//Returns 2 if program has array issue
	}

	fread_s(compressedDataArray, fileSize, sizeof(short), (fileSize / sizeof(short)), bitStreamFile);

	int maxBitsPerIndex = sizeof(short int) * BITS_PER_BYTE;													//The amount of bits for each value in the compressedDataArrayIndex
	int bitsLeftInIndex = maxBitsPerIndex;																		//The current amount of bits that is left in the compressedDataArray for a given index
	double maxBitValue = (pow(2, compressionBitValue) - 1);														//Finds the max value of the user entered amount of bits if every bit was 1


	short int bitmaskArray[17] = { 0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff, 0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff };

	float currentValue = 0;
	int compressedDataArrayIndex = 0 + (HEADER_LENGTH_BYTES / sizeof(short));										//The index for the compressed data array (which skips over header length)

	for (int i = 0; i < totalAmountValuesStored; i++) {

		currentValue = compressedDataArray[compressedDataArrayIndex];

		if (bitsLeftInIndex <= compressionBitValue) {

			currentValue = (unsigned short int) currentValue & bitmaskArray[bitsLeftInIndex];

			currentValue = (unsigned short int) currentValue << (compressionBitValue - bitsLeftInIndex);

			compressedDataArrayIndex++;

			currentValue = (unsigned short int) currentValue | ((compressedDataArray[compressedDataArrayIndex] >> (maxBitsPerIndex - (compressionBitValue - bitsLeftInIndex))) & bitmaskArray[(compressionBitValue - bitsLeftInIndex)]);

			bitsLeftInIndex = maxBitsPerIndex - (compressionBitValue - bitsLeftInIndex);

		}
		else {

			currentValue = (bitmaskArray[compressionBitValue] & (((unsigned short int) currentValue) >> (bitsLeftInIndex - compressionBitValue)));

			bitsLeftInIndex = bitsLeftInIndex - compressionBitValue;
		}

		currentValue = currentValue / (float)maxBitValue;

		currentValue = currentValue * maxValue;

		currentValue = currentValue + minValue;

		uncompressedDataArray[i] = currentValue;

	}
	free(compressedDataArray);

	printf_s("RMSE value for %d, is %f%%\n", compressionBitValue, calulateRMSE(uncompressedDataArray, totalAmountValuesStored) * 100);

	free(uncompressedDataArray);
	fclose(bitStreamFile);
	return 0;
}

float calulateRMSE(float* uncompressedDataArray, int totalAmountValuesStored) {

	FILE* baseValuesDataFile = NULL;
	fopen_s(&baseValuesDataFile, INPUTFILE_NAME, "r");												//Opens the verts.txt file and sets it equal to the uncompressedDataFile

	if (baseValuesDataFile == NULL) {
		printf_s("Error with the vert.txt file!");													//Displays an error message to the user
		return 0;																					//Returns 0
	}

	float* baseDataArray = malloc(totalAmountValuesStored * sizeof(float));							//A data array of the values once they have been decompressed (stored as floats)
	int baseDataArrayIndex = 0;
	if (baseDataArray == 0) {
		printf_s("Error with the base data array. RMSE not calulated.\n");
		return 1;																					//returns 1 if error with array
	}

	int numberRows = totalAmountValuesStored / FLOATS_PER_LINE;
	for (int i = 0; i < numberRows; i++) {

		fscanf_s(baseValuesDataFile, "%*d: %f %f %f %*lf %*lf %*s %*lf %*lf %*lf\n", &baseDataArray[baseDataArrayIndex], &baseDataArray[baseDataArrayIndex + 1], &baseDataArray[baseDataArrayIndex + 2]);

		baseDataArrayIndex += FLOATS_PER_LINE;
	}

	float differenceSquaredTotalled = 0;															//The sum of all the predicted values (uncompressed data) from the observed data (base data) squared

	for (int i = 0; i < totalAmountValuesStored; i++) {

		differenceSquaredTotalled += (float)pow((baseDataArray[i] - uncompressedDataArray[i]), 2);  //Gets the sum of all of the (predicted values - the observed values)^2

	}
	differenceSquaredTotalled = differenceSquaredTotalled / totalAmountValuesStored;				//Gets the sum of the difference in values squared and divides that by total amount of values

	float RMSEValue = sqrtf(differenceSquaredTotalled);												//The rms error value of the given set of data.

	free(baseDataArray);
	fclose(baseValuesDataFile);
	return RMSEValue;
}