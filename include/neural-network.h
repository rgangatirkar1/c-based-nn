#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

/*
basic definitions for neural network, built on top of each other
*/
#define INPUT_SIZE 784
#define HIDDEN_LAYER_ONE_SIZE 512
#define HIDDEN_LAYER_TWO_SIZE 128
#define OUTPUT_SIZE 10
#define NO_TRAINING_EXAMPLES 60000


struct training_example {
    uint8_t pixels[INPUT_SIZE];
    uint8_t label;
}; 

struct training_example examples[NO_TRAINING_EXAMPLES];

struct neural_network {
    float input_weights[INPUT_SIZE][HIDDEN_LAYER_ONE_SIZE];
    float h1bias[HIDDEN_LAYER_ONE_SIZE];
    float h1weights[HIDDEN_LAYER_ONE_SIZE][HIDDEN_LAYER_TWO_SIZE];
    float h2bias[HIDDEN_LAYER_TWO_SIZE];
    float h2weights[HIDDEN_LAYER_TWO_SIZE][OUTPUT_SIZE];
    float outbias[OUTPUT_SIZE];
    float output[OUTPUT_SIZE];
    float softmaxed_output[OUTPUT_SIZE];
};

struct neural_network main_network; 
float loss;
float accuracy;

int image_reader();
int neural_network_init();
float randn(float, float);
float ReLU(float);
void softmax();
void forward_pass();
float calculate_loss();
void stochastic_gd();