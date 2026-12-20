#pragma once

#include "Matrix.hpp"

typedef struct {
	int count;
	int rows;
	int columns;
	unsigned char* pixels;
	unsigned char* labels;
} Dataset;

Dataset* datasetLoad(const char* imageFile, const char* labelFile);
void datasetFree(Dataset* d);
Matrix* datasetImage(Dataset* d, int index);
Matrix* datasetLabel(Dataset* d, int index, int classes);
