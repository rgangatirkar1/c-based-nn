#include <neural-network.h>
#include <math.h>

extern struct neural_network main_network; 

int neural_network_init() {

    /*uses He initialization to initialize weights of neural network */
    struct neural_network *temp = &main_network;

    // initialize input -> h1
    for (int i = 0; i < INPUT_SIZE; i++) {
        for (int j = 0; j < HIDDEN_LAYER_ONE_SIZE; j++) {
            (temp -> input_weights)[i][j] = randn(0, sqrt(2/INPUT_SIZE));
        }
    }

    //initialize h1 -> h2
    for (int i = 0; i < HIDDEN_LAYER_ONE_SIZE; i++) {
        (temp -> h1bias)[i] = 0;
        for (int j = 0; j < HIDDEN_LAYER_TWO_SIZE; j++) {
            (temp -> h1weights)[i][j] = randn(0, sqrt(2/HIDDEN_LAYER_ONE_SIZE));
        }
    }

    //iniitalize h2 -> output
    for (int i = 0; i < HIDDEN_LAYER_TWO_SIZE; i++) {
        (temp -> h2bias)[i] = 0;
        for (int j = 0; j < OUTPUT_SIZE; j++) {
          (temp -> h2weights)[i][j] = randn(0, sqrt(2/HIDDEN_LAYER_TWO_SIZE));
        }
    }

    //initalize output biases
    for (int i = 0; i < OUTPUT_SIZE; i++) {
      (temp -> outbias)[i] = 0;
    }

    return 0;
}

/*
Marsaglia polar method helper function to generate random normal numbers
Source: https://phoxis.org/2013/05/04/generating-random-numbers-from-normal-distribution-in-c/
*/


float randn (float mu, float sigma) {
  float U1, U2, W, mult;
  static float X1, X2;
  static int call = 0;
 
  if (call == 1)
    {
      call = !call;
      return (mu + sigma * (float) X2);
    }
 
  do
    {
      U1 = -1 + ((float) rand () / RAND_MAX) * 2;
      U2 = -1 + ((float) rand () / RAND_MAX) * 2;
      W = pow (U1, 2) + pow (U2, 2);
    }
  while (W >= 1 || W == 0);
 
  mult = sqrt ((-2 * log (W)) / W);
  X1 = U1 * mult;
  X2 = U2 * mult;
 
  call = !call;
 
  return (mu + sigma * (float) X1);
}