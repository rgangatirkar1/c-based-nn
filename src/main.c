#include <neural-network.h>

extern float loss;
extern float accuracy;
extern struct neural_network main_network;

int main() {
    image_reader();
    neural_network_init();
    struct neural_network *temp = &main_network;

    
    return 0;
}