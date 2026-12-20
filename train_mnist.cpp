#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include "Matrix.hpp"
#include "nn.hpp"
#include "dataset.hpp"

using namespace std;

static double accuracy(NN* net, Dataset* test){
	int correct = 0;
	for(int i = 0; i < test->count; i++){
		Matrix* image = datasetImage(test, i);
		Matrix* prediction = networkPredict(net, image);
		if(matrixArgmax(prediction) == test->labels[i]){
			correct++;
		}
		matrixFree(image);
		matrixFree(prediction);
	}
	return 100.0 * correct / test->count;
}

static void shuffle(int* order, int n){
	for(int i = n - 1; i > 0; i--){
		int j = rand() % (i + 1);
		int t = order[i];
		order[i] = order[j];
		order[j] = t;
	}
}

static void drawDigit(Dataset* d, int index){
	const char* shades = " .:-=+*#%@";
	unsigned char* pixels = d->pixels + (size_t) index * d->rows * d->columns;
	for(int r = 0; r < d->rows; r += 2){
		for(int c = 0; c < d->columns; c++){
			int top = pixels[r * d->columns + c];
			int bottom = pixels[(r + 1) * d->columns + c];
			int p = top > bottom ? top : bottom;
			cout << shades[p * 9 / 255];
		}
		cout << endl;
	}
}

int main(int argc, char** argv){
	int epochs = argc > 1 ? atoi(argv[1]) : 3;
	int hidden = argc > 2 ? atoi(argv[2]) : 100;
	double learningRate = argc > 3 ? atof(argv[3]) : 0.05;
	srand(42);

	Dataset* train = datasetLoad("data/train-images-idx3-ubyte", "data/train-labels-idx1-ubyte");
	Dataset* test = datasetLoad("data/t10k-images-idx3-ubyte", "data/t10k-labels-idx1-ubyte");
	if(!train || !test){
		return 1;
	}

	int pixels = train->rows * train->columns;
	NN* net = createNetwork(pixels, hidden, 10, learningRate, 1, SOFTMAX_OUTPUT);
	int* order = (int*) malloc(train->count * sizeof(int));
	for(int i = 0; i < train->count; i++){
		order[i] = i;
	}

	cout << fixed << setprecision(2);
	cout << "Training a " << pixels << "-" << hidden << "-10 network on " << train->count
		<< " images, testing on " << test->count << endl;

	for(int epoch = 1; epoch <= epochs; epoch++){
		auto start = chrono::steady_clock::now();
		shuffle(order, train->count);
		for(int i = 0; i < train->count; i++){
			Matrix* image = datasetImage(train, order[i]);
			Matrix* label = datasetLabel(train, order[i], 10);
			networkTrain(net, image, label);
			matrixFree(image);
			matrixFree(label);
		}
		double seconds = chrono::duration<double>(chrono::steady_clock::now() - start).count();
		cout << "Epoch " << epoch << ": " << accuracy(net, test) << "% of test digits correct ("
			<< setprecision(1) << seconds << " s)" << setprecision(2) << endl;
	}

	networkSave(net, "mnist.net");
	NN* loaded = networkLoad("mnist.net");
	if(!loaded){
		return 1;
	}
	cout << "Saved to mnist.net. The reloaded network gets " << accuracy(loaded, test) << "%" << endl;

	for(int i = 0; i < 3; i++){
		Matrix* image = datasetImage(test, i);
		Matrix* prediction = networkPredict(loaded, image);
		int guess = matrixArgmax(prediction);
		cout << endl;
		drawDigit(test, i);
		cout << "Label " << (int) test->labels[i] << ", network says " << guess << " ("
			<< 100 * prediction->entries[guess][0] << "% sure)" << endl;
		matrixFree(image);
		matrixFree(prediction);
	}

	free(order);
	networkFree(net);
	networkFree(loaded);
	datasetFree(train);
	datasetFree(test);
}
