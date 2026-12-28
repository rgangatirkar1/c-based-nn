
/*
helper file to read images 
*/
#include <neural-network.h>

extern struct training_example examples[NO_TRAINING_EXAMPLES];

int image_reader() {
    struct training_example temp;
    uint8_t temp_pixels[INPUT_SIZE];
    uint8_t temp_label;

    memset(&temp, 0, sizeof(struct training_example));
    memset(temp_pixels, 0, sizeof(temp_pixels));
    memset(&temp_label, 0, sizeof(uint8_t));

    FILE *image_file = fopen("../images/train-images-idx3-ubyte", "rb");
    FILE *label_file = fopen("../images/train-labels-idx1-ubyte", "rb");

    if ((image_file == NULL) || (label_file == NULL)) {
        fprintf(stderr, "Failed to open files!\n");
        return -1;
    }

    //jump ahead in the files to read the images and corresponding labels

    fseek(image_file, 16, SEEK_SET);
    fseek(label_file, 8, SEEK_SET);


    for (int i = 0; i < NO_TRAINING_EXAMPLES; i++) {
        fread(temp_pixels, INPUT_SIZE, 1, image_file);
        fread(&temp_label, sizeof(uint8_t), 1, label_file);
        
        //store the values in the approipri
        memcpy(&temp.pixels, temp_pixels, sizeof(temp_pixels));
        memcpy(&temp.label, &temp_label, sizeof(uint8_t));
        memcpy(&examples[i], &temp, sizeof(struct training_example));

        //clear for next run
        memset(&temp, 0, sizeof(struct training_example));
        memset(temp_pixels, 0, sizeof(temp_pixels));
        memset(&temp_label, 0, sizeof(uint8_t));
    }

    fclose(label_file);
    fclose(image_file);
    return 0;
}

