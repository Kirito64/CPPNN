#pragma once

#include "Matrix.hpp"

typedef enum { SIGMOID_OUTPUT, SOFTMAX_OUTPUT } OutputType;

typedef struct{
	int input;
	int hidden;
	int output;
	double learningRate;
	Matrix* hiddenWeights;
	Matrix* outputWeights;
	int bias;
	OutputType outputType;

} NeuralNetwork;

typedef NeuralNetwork NN;
NN* createNetwork(int input, int hidden,int output, double learningRate, int bias, OutputType outputType);
void networkTrain(NN* net, Matrix* inputdata, Matrix* outputdata);
Matrix* networkPredict(NN* net, Matrix* input);
void networkSave(NN* net, const char* filename);
NN* networkLoad(const char* filename);
void networkFree(NN* net);
