#include "dataset.hpp"
#include <cstdio>
#include <cstdlib>
#include <iostream>

using namespace std;

static int readInt(FILE* f){
	unsigned char b[4];
	if(fread(b, 1, 4, f) != 4){
		return -1;
	}
	return (b[0] << 24) | (b[1] << 16) | (b[2] << 8) | b[3];
}

static FILE* openIdx(const char* filename, int magic){
	FILE* f = fopen(filename, "rb");
	if(!f){
		cerr << "Could not open " << filename << ". Run make data first." << endl;
		return NULL;
	}
	if(readInt(f) != magic){
		cerr << filename << " is not an MNIST file" << endl;
		fclose(f);
		return NULL;
	}
	return f;
}

Dataset* datasetLoad(const char* imageFile, const char* labelFile){
	FILE* images = openIdx(imageFile, 0x803);
	FILE* labels = openIdx(labelFile, 0x801);
	if(!images || !labels){
		if(images) fclose(images);
		if(labels) fclose(labels);
		return NULL;
	}

	Dataset* d = (Dataset*) malloc(sizeof(Dataset));
	d->count = readInt(images);
	d->rows = readInt(images);
	d->columns = readInt(images);
	int labelCount = readInt(labels);
	size_t size = (size_t) d->count * d->rows * d->columns;
	d->pixels = (unsigned char*) malloc(size);
	d->labels = (unsigned char*) malloc(d->count);

	bool ok = labelCount == d->count
		&& fread(d->pixels, 1, size, images) == size
		&& fread(d->labels, 1, d->count, labels) == (size_t) d->count;
	fclose(images);
	fclose(labels);

	if(!ok){
		cerr << "Could not read " << imageFile << " with " << labelFile << endl;
		datasetFree(d);
		return NULL;
	}
	return d;
}

void datasetFree(Dataset* d){
	free(d->pixels);
	free(d->labels);
	free(d);
}

Matrix* datasetImage(Dataset* d, int index){
	int size = d->rows * d->columns;
	Matrix* m = createMatrix(size, 1);
	unsigned char* pixels = d->pixels + (size_t) index * size;
	for(int i = 0; i < size; i++){
		m->entries[i][0] = pixels[i] / 255.0;
	}
	return m;
}

Matrix* datasetLabel(Dataset* d, int index, int classes){
	Matrix* m = createMatrix(classes, 1);
	matrixFill(m, 0);
	m->entries[d->labels[index]][0] = 1;
	return m;
}
