#include <neural-network.h>

extern struct neural_network main_network; 

float calculate_loss(struct training_example *example) {
    struct neural_network *temp = &main_network;
    uint8_t true_label = example -> label;
    float epsilon = 1e-7f;
    return -logf((temp -> softmaxed_output)[true_label] + epsilon) ;
}