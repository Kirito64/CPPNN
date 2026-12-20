#include "nn.hpp"
#include "Matrix.hpp"
#include "activations.hpp"
#include "ops.hpp"
#include <cstdlib>

#define MAXCHAR  1000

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

NN* createNetwork(int input, int hidden, int output, double learningRate, int bias){
	NN* net = (NN*) malloc(sizeof(NN));

	net->bias = bias;
	net->input = input+bias;
	net->hidden = hidden;
	net->output = output;
	net->learningRate = learningRate;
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
	Matrix* outputOutputs = apply(sigmoid, outputInputs);

	//Errors 
	Matrix* outputErrors = subtract(output, outputOutputs);
	Matrix* transposedOutputWeights = transpose(net->outputWeights);
	Matrix* backErrors = dot(transposedOutputWeights, outputErrors);
	Matrix* hiddenErrors = createMatrix(net->hidden, 1);
	for(int i = 0; i < net->hidden; i++){
		hiddenErrors->entries[i][0] = backErrors->entries[i][0];
	}

	//Backpropagation output layer
	Matrix* sigmoidprimemat = sigmoidPrime(outputOutputs);
	Matrix* mul = multiply(outputErrors, sigmoidprimemat);
	Matrix* transed = transpose(hiddenWithBias);
	Matrix* dotmat = dot(mul, transed);
	Matrix* scaledMat = scale(net->learningRate, dotmat);
	Matrix* addedMat = add(net->outputWeights, scaledMat);

	matrixFree(net->outputWeights);
	net->outputWeights = addedMat;

	matrixFree(sigmoidprimemat);
	matrixFree(mul);
	matrixFree(transed);
	matrixFree(dotmat);
	matrixFree(scaledMat);

	//backpropagation hidden layer with
	sigmoidprimemat = sigmoidPrime(hiddenOutputs);
	mul = multiply(hiddenErrors, sigmoidprimemat);
	transed = transpose(x);
	dotmat = dot(mul, transed);
	scaledMat = scale(net->learningRate, dotmat);
	addedMat = add(net->hiddenWeights, scaledMat);

	matrixFree(net->hiddenWeights);
	net->hiddenWeights = addedMat;

	matrixFree(sigmoidprimemat);
	matrixFree(mul);
	matrixFree(transed);
	matrixFree(dotmat);
	matrixFree(scaledMat);

	//Free up all the temporary Matrises 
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
	Matrix* outputOutputs = apply(sigmoid, outputInputs);

	matrixFree(x);
	matrixFree(hiddenInputs);
	matrixFree(hiddenOutputs);
	matrixFree(hiddenWithBias);
	matrixFree(outputInputs);
	return outputOutputs;
}
