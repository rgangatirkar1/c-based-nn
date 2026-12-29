#include <neural-network.h>


extern struct neural_network main_network;

float ReLU(float value) {
    return value <= 0.0f ? 0.0f : value;
}

void softmax() {
    struct neural_network *temp = &main_network;
    float total_sum = 0.0;
    memset(temp -> softmaxed_output, 0, OUTPUT_SIZE);
    for (int i = 0; i < OUTPUT_SIZE; i++) {
        total_sum += exp((temp -> output)[i]); 
    }

    
    for (int i = 0; i < OUTPUT_SIZE; i++) {
        (temp -> softmaxed_output)[i] = (exp((temp -> output)[i])) / (total_sum);
    }
}



