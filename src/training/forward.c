#include <neural-network.h>

extern struct neural_network main_network;
extern struct training_example examples[NO_TRAINING_EXAMPLES];


/* 
neural network structure:

z1 = (sum of input weights * neuron) + h1 bias
a1 = ReLU(z1)

z2 = (sum of hidden layer 1 weights * a1) + h2 bias
a2 = ReLU(z2)

output = (sum of hidden layer 2 weights * a2) + output bias
softmax output
*/

void forward_pass() {
    struct neural_network *temp = &main_network;
    struct training_example *curr_example = &examples;
    float intermediate_h1 [HIDDEN_LAYER_ONE_SIZE];
    float intermediate_h2 [HIDDEN_LAYER_TWO_SIZE];
    memset(intermediate_h1, 0, HIDDEN_LAYER_ONE_SIZE);
    memset(intermediate_h2, 0, HIDDEN_LAYER_TWO_SIZE);

    for (int i = 0; i < NO_TRAINING_EXAMPLES; i++) {
        curr_example = &examples[i];
        for (int j = 0; j < HIDDEN_LAYER_ONE_SIZE; j++) {
            for (int x = 0; x < INPUT_SIZE; x++) {
                intermediate_h1[j] += (temp -> input_weights)[x][j] * (examples -> pixels)[x];
            }
            intermediate_h1[j] += (temp -> h1bias[j]);
            intermediate_h1[j] = ReLU(intermediate_h1[j]);
        }


        for (int j = 0; j < HIDDEN_LAYER_TWO_SIZE; j++) {
            for (int x = 0; x < HIDDEN_LAYER_ONE_SIZE; x++) {
                intermediate_h2[j] += (temp -> h1weights)[x][j] * intermediate_h1[x];
            }
            intermediate_h2[j] += (temp -> h2bias[j]);
            intermediate_h2[j] = ReLU(intermediate_h2[j]);
        }


        for (int j = 0; j < OUTPUT_SIZE; j++) {
            for (int x = 0; x < HIDDEN_LAYER_TWO_SIZE; x++) {
                (temp -> output)[j] += (temp -> h1weights)[x][j] * intermediate_h1[x];
            }
            (temp -> output)[j] += (temp -> outbias[j]);
        }

        softmax();

        //maintain running average loss
        loss += (calculate_loss(curr_example) - loss) / (i+1);
        fprintf(stdout, "Current averaage loss: %f\n", loss);
        //clear intermediates for next run
        memset(intermediate_h1, 0, HIDDEN_LAYER_ONE_SIZE);
        memset(intermediate_h2, 0, HIDDEN_LAYER_TWO_SIZE);
        memset(temp -> output, 0, OUTPUT_SIZE);
    }
}