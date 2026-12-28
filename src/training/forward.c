#include <neural-network.h>

extern struct neural_network main_network;

/* 
neural network structure:

z1 = (sum of input weights * neuron) + h1 bias
a1 = ReLU(z1)

z2 = (sum of hidden layer 1 weights * a1) + h2 bias
a2 = ReLU(z2)

output = (sum of hidden layer 2 weights * a2) + output bias
softmax output
*/

int forward_pass() {
    struct neural_network *temp = &main_network;
    float intermediate_h1 [512];
    float intermediate_h2 [128];
    memset(intermediate_h1, 0, 512);
    memset(intermediate_h2, 0, 128);

    for (int i = 0; i < NO_TRAINING_EXAMPLES; i++) {
        
        /* compute hidden layer one intermediates */

        for (int j = 0; j < )
    }
}