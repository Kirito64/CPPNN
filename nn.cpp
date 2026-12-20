#include "nn.hpp"
#include "Matrix.hpp"
#include "activations.hpp"
#include "ops.hpp"
#include <cstdio>
#include <cstdlib>
#include <iostream>

static Matrix* withBias(NN* net, Matrix* v){
	Matrix* x = createMatrix(v->rows + net->bias, v->columns);
	for(int i = 0; i < v->rows; i++){
		x->entries[i][0] = v->entries[i][0];
	}
	if(net->bias){
		x->entries[v->rows][0] = 1;
	}
	return x;
}

static Matrix* activateOutput(NN* net, Matrix* m){
	if(net->outputType == SOFTMAX_OUTPUT){
		return softmax(m);
	}
	return apply(sigmoid, m);
}

static void addOuterProduct(Matrix* weights, double rate, Matrix* delta, Matrix* x){
	for(int i = 0; i < weights->rows; i++){
		double step = rate * delta->entries[i][0];
		for(int j = 0; j < weights->columns; j++){
			weights->entries[i][j] += step * x->entries[j][0];
		}
	}
}

NN* createNetwork(int input, int hidden, int output, double learningRate, int bias, OutputType outputType){
	NN* net = (NN*) malloc(sizeof(NN));

	net->bias = bias;
	net->input = input+bias;
	net->hidden = hidden;
	net->output = output;
	net->learningRate = learningRate;
	net->outputType = outputType;
	Matrix* hidden_layer = createMatrix(hidden, input+bias);
	Matrix* output_layer = createMatrix(output, hidden+bias);
	matrixRandom(hidden_layer, hidden);
	matrixRandom(output_layer, output);
	net->hiddenWeights = hidden_layer;
	net->outputWeights = output_layer;
	return net;
}

void networkTrain(NN* net, Matrix* input, Matrix* output){
	Matrix* x = withBias(net, input);

	//forward propogation
	Matrix* hiddenInputs = dot(net->hiddenWeights, x);
	Matrix* hiddenOutputs = apply(sigmoid, hiddenInputs);
	Matrix* hiddenWithBias = withBias(net, hiddenOutputs);
	Matrix* outputInputs = dot(net->outputWeights, hiddenWithBias);
	Matrix* outputOutputs = activateOutput(net, outputInputs);

	//Errors 
	Matrix* outputErrors = subtract(output, outputOutputs);
	Matrix* transposedOutputWeights = transpose(net->outputWeights);
	Matrix* backErrors = dot(transposedOutputWeights, outputErrors);
	Matrix* hiddenErrors = createMatrix(net->hidden, 1);
	for(int i = 0; i < net->hidden; i++){
		hiddenErrors->entries[i][0] = backErrors->entries[i][0];
	}

	//Backpropagation output layer
	Matrix* outputDelta;
	if(net->outputType == SOFTMAX_OUTPUT){
		outputDelta = copyMatrix(outputErrors);
	}
	else{
		Matrix* sigmoidprimemat = sigmoidPrime(outputOutputs);
		outputDelta = multiply(outputErrors, sigmoidprimemat);
		matrixFree(sigmoidprimemat);
	}
	addOuterProduct(net->outputWeights, net->learningRate, outputDelta, hiddenWithBias);

	//backpropagation hidden layer
	Matrix* sigmoidprimemat = sigmoidPrime(hiddenOutputs);
	Matrix* hiddenDelta = multiply(hiddenErrors, sigmoidprimemat);
	addOuterProduct(net->hiddenWeights, net->learningRate, hiddenDelta, x);

	//Free up all the temporary Matrises 
	matrixFree(outputDelta);
	matrixFree(sigmoidprimemat);
	matrixFree(hiddenDelta);
	matrixFree(x);
	matrixFree(hiddenInputs);
	matrixFree(hiddenOutputs);
	matrixFree(hiddenWithBias);
	matrixFree(transposedOutputWeights);
	matrixFree(backErrors);
	matrixFree(hiddenErrors);
	matrixFree(outputInputs);
	matrixFree(outputOutputs);
	matrixFree(outputErrors);
}


Matrix* networkPredict(NN* net, Matrix* input){
	Matrix* x = withBias(net, input);
	Matrix* hiddenInputs = dot(net->hiddenWeights, x);
	Matrix* hiddenOutputs = apply(sigmoid, hiddenInputs);
	Matrix* hiddenWithBias = withBias(net, hiddenOutputs);
	Matrix* outputInputs = dot(net->outputWeights, hiddenWithBias);
	Matrix* outputOutputs = activateOutput(net, outputInputs);

	matrixFree(x);
	matrixFree(hiddenInputs);
	matrixFree(hiddenOutputs);
	matrixFree(hiddenWithBias);
	matrixFree(outputInputs);
	return outputOutputs;
}

static void writeMatrix(FILE* f, Matrix* m){
	for(int i = 0; i < m->rows; i++){
		for(int j = 0; j < m->columns; j++){
			fprintf(f, "%.17g\n", m->entries[i][j]);
		}
	}
}

static bool readMatrix(FILE* f, Matrix* m){
	for(int i = 0; i < m->rows; i++){
		for(int j = 0; j < m->columns; j++){
			if(fscanf(f, "%lf", &m->entries[i][j]) != 1){
				return false;
			}
		}
	}
	return true;
}

void networkSave(NN* net, const char* filename){
	FILE* f = fopen(filename, "w");
	if(!f){
		std::cerr << "Could not write " << filename << std::endl;
		return;
	}
	fprintf(f, "%d %d %d %d %d %.17g\n", net->input - net->bias, net->hidden, net->output,
		net->bias, (int) net->outputType, net->learningRate);
	writeMatrix(f, net->hiddenWeights);
	writeMatrix(f, net->outputWeights);
	fclose(f);
}

NN* networkLoad(const char* filename){
	FILE* f = fopen(filename, "r");
	if(!f){
		std::cerr << "Could not open " << filename << std::endl;
		return NULL;
	}
	int input, hidden, output, bias, outputType;
	double learningRate;
	if(fscanf(f, "%d %d %d %d %d %lf", &input, &hidden, &output, &bias, &outputType, &learningRate) != 6){
		std::cerr << filename << " is not a saved network" << std::endl;
		fclose(f);
		return NULL;
	}
	NN* net = createNetwork(input, hidden, output, learningRate, bias, (OutputType) outputType);
	if(!readMatrix(f, net->hiddenWeights) || !readMatrix(f, net->outputWeights)){
		std::cerr << filename << " is missing weights" << std::endl;
		networkFree(net);
		net = NULL;
	}
	fclose(f);
	return net;
}

void networkFree(NN* net){
	matrixFree(net->hiddenWeights);
	matrixFree(net->outputWeights);
	free(net);
}
