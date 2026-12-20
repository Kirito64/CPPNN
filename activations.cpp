#include "activations.hpp"
#include <math.h>
#include "ops.hpp"

double sigmoid(double input){
	return (1.0/(1 + exp(-1*input)));
}

Matrix* softmax(Matrix* m){
	double max = m->entries[0][0];
	for( int i =0 ; i < m->rows; i++){
		for( int j =0 ; j < m->columns; j++){
			if(m->entries[i][j] > max){
				max = m->entries[i][j];
			}
		}
	}

	double total = 0;
	Matrix* mat = createMatrix(m->rows, m->columns);

	for( int i = 0 ; i < m->rows ; i++){
		for( int j = 0 ; j < m->columns; j++){
			mat->entries[i][j] = exp(m->entries[i][j] - max);
			total += mat->entries[i][j];
		}
	}

	for( int i = 0 ; i < m->rows ; i++){
		for( int j = 0 ; j < m->columns; j++){
			mat->entries[i][j] /= total;
		}
	}

	return mat;
}

Matrix* sigmoidPrime(Matrix* m){
	Matrix* mat = createMatrix(m->rows, m->columns);
	matrixFill(mat, 1);
	Matrix* subtracted = subtract(mat, m);
	Matrix* multiplied = multiply(m, subtracted);
	
	matrixFree(subtracted);
	matrixFree(mat);
	return multiplied;
}
