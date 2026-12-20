CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra
HEADERS = $(wildcard *.hpp)
LIB = Matrix.o ops.o nn.o activations.o dataset.o

MNIST_URL = https://storage.googleapis.com/cvdf-datasets/mnist
MNIST_FILES = train-images-idx3-ubyte train-labels-idx1-ubyte t10k-images-idx3-ubyte t10k-labels-idx1-ubyte

run: main
	./main

mnist: train_mnist data
	./train_mnist

main: main.o $(LIB)
	$(CXX) $(CXXFLAGS) $^ -o $@ -lm

train_mnist: train_mnist.o $(LIB)
	$(CXX) $(CXXFLAGS) $^ -o $@ -lm

data: $(addprefix data/,$(MNIST_FILES))

data/%:
	mkdir -p data
	curl -sSfL $(MNIST_URL)/$*.gz | gunzip > $@.tmp && mv $@.tmp $@

%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f *.o main train_mnist

.PHONY: run mnist data clean
