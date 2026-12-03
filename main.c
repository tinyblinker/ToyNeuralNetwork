#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEARNING_RATE 0.0005f
#define INPUT_SIZE 784
#define HIDDEN_SIZE 256
#define OUTPUT_SIZE 10
#define TRAIN_IMG_PATH "data/train-images.idx3-ubyte"
#define TRAIN_LBL_PATH "data/train-labels.idx1-ubyte"
#define IMAGE_SIZE 28
#define TRAIN_SPLIT 0.8
#define EPOCHS 20

// a dense layer's struct
// *weight_momentum matrix for optimization
// *weight matrix
// *biases matrix
// *bias_momentum matrix for optimization
typedef struct {
  float *weight, *biases, *weight_momentum, *bias_momentum;
  int input_size, output_size;
} Layer;

// Network consists of the hidden Layer & output Layer
typedef struct {
  Layer hidden, output;
} NetWork;

// InputData for training & distinguish
typedef struct {
  unsigned char *images, *labels; // the images' pixel data & their labels
  int nImages;                    // the number of the images
} InputData;

// TODO: add more layers
// ini a Layer
// Layer: hidden layer & output layer
// in_size: the layer's input data's size
// out_size: the layer's output data's size
void init_layer(Layer *layer, int in_size, int out_size) {
  int n = in_size * out_size;
  float scale = sqrtf(2.0f / in_size);

  layer->input_size = in_size;
  layer->output_size = out_size;
  layer->weight =
      malloc(n * sizeof(float)); // init weight matrix(with dirty data)
  layer->biases =
      calloc(out_size, sizeof(float)); // init the weight-biases matrix all as 0
  layer->weight_momentum = calloc(n, sizeof(float)); // weight momentum matrix
  layer->bias_momentum =
      calloc(out_size, sizeof(float)); // biases momentum matrix

  // init weight for the weight matrix
  // we should gurattee the signal not bomb or weak in the progress of
  // forwarding
  for (int i = 0; i < n; i++) {
    layer->weight[i] = ((float)rand() / RAND_MAX - 0.5f) * 2 * scale;
  }
  return;
}

// read_mnist_images: read InputData's images part
// images: images's data, nImages: images' data, filename: InputData's filename
void read_mnist_images(const char *filename, unsigned char **images,
                       int *nImages) {
  FILE *file = fopen(filename, "rb");
  if (!file) {
    exit(1);
  }

  int temp, rows, cols;
  fread(&temp, sizeof(int), 1, file);
  fread(nImages, sizeof(int), 1, file);
  // swap the data's bit order to get the right number
  // (since fread let us read a reversed order of data)
  *nImages = __builtin_bswap32(*nImages);

  fread(&rows, sizeof(int), 1, file);
  fread(&cols, sizeof(int), 1, file);
  rows = __builtin_bswap32(rows);
  cols = __builtin_bswap32(cols);

  *images = malloc((*nImages) * IMAGE_SIZE * IMAGE_SIZE);
  fread(*images, sizeof(unsigned char), (*nImages) * IMAGE_SIZE * IMAGE_SIZE,
        file);
  fclose(file);
  return;
}

// read labels as data, put them in the "Input data"
void read_mnist_labels(const char *filename, unsigned char **labels,
                       int *nLabels) {
  FILE *file = fopen(filename, "rb");
  if (!file) {
    exit(1);
  }

  int temp;
  fread(&temp, sizeof(int), 1, file);
  fread(nLabels, sizeof(int), 1, file);
  *nLabels = __builtin_bswap32(*nLabels);

  // base on 'nLabels' to read all the Labels to 'unsigned char **labels'
  *labels = malloc(*nLabels);
  fread(*labels, sizeof(unsigned char), *nLabels, file);
  fclose(file);
  return;
}

// nImages: the number of the images
void shuffle_data(unsigned char *images, unsigned char *labels, int nImages) {
  for (int i = nImages - 1; i > 0; i--) {  // i iter form nImages-1 to 1
    int j = rand() % (i + 1);              // get a random num between 0..i
    for (int k = 0; k < INPUT_SIZE; k++) { // swap pixel by pixel
      // exchange the "[i * INPUT_SIZE + k]" "[j * INPUT_SIZE + k]"
      // swap the NO.i & NO.j of the photo
      unsigned char temp = images[i * INPUT_SIZE + k];
      images[i * INPUT_SIZE + k] = images[j * INPUT_SIZE + k];
      images[j * INPUT_SIZE + k] = temp;
    }
    // swap the label of the NO.i & NO.j
    unsigned char temp = labels[i];
    labels[i] = labels[j];
    labels[j] = temp;
  }
}

// spread forward
void forward(Layer *layer, float *input, float *output, int relu) {
  // add biases for this layer
  for (int i = 0; i < layer->output_size; i++) {
    output[i] = layer->biases[i];
  }

  // iter this layer's input data
  for (int j = 0; j < layer->input_size; j++) {
    float in_j = input[j];
    if (in_j == 0.0f) { // when encounter 0, result must be 0, so skip it
      continue;
    }
    // get this layer's weight array, acc them as an "output" weight
    float *weight_row = &layer->weight[j * layer->output_size];
    // cal this line's total weight, collect as a output weight
    for (int i = 0; i < layer->output_size; i++) {
      output[i] += in_j * weight_row[i];
    }
  }
}

// the main function for training this neural network
float *train(NetWork *net, float *input, int label, float lr) {
  static float final_output[OUTPUT_SIZE]; // the output of the output layer
  float hidden_output[OUTPUT_SIZE];       // the output of the hidden layer
  float output_grad[OUTPUT_SIZE] = {0},
        hidden_grad[HIDDEN_SIZE] = {
            0}; // the gradient of the hidden and the output layer

  // spread forward
  forward(&net->hidden, input, hidden_output, 1);
  float a = 1;
  return &a;
}

int main() {
  NetWork net;          // create a net(hidden layer + output layer)
  InputData data = {0}; // the input data as Train data(?), target objects(?)
  float learning_rate = LEARNING_RATE, img[INPUT_SIZE]; // set learnig_rate
  clock_t start, end;
  double cpu_time_used;

  srand(time(
      NULL)); // use time as seed to Generate Radom numbers(use rand() later)

  // init the 'hidden' & 'output' layers
  init_layer(&net.hidden, INPUT_SIZE, HIDDEN_SIZE);
  init_layer(&net.output, HIDDEN_SIZE, OUTPUT_SIZE);

  // read the mnist images
  read_mnist_images(TRAIN_IMG_PATH, &data.images, &data.nImages);
  read_mnist_labels(TRAIN_LBL_PATH, &data.labels, &data.nImages);

  // randomly wash the data: shffle the data
  shuffle_data(data.images, data.labels, data.nImages);

  // train_size:set the size of the training datas;test_size:set the size of the
  // datas for test
  int train_size = (int)(data.nImages * TRAIN_SPLIT);
  int test_size = data.nImages - train_size;

  // training for EPOCHS
  for (int epoch; epoch < EPOCHS; epoch++) {
    start = clock();
    shuffle_data(data.images, data.labels, train_size);
    float total_loss = 0;                  // loss rate
    for (int i = 0; i < train_size; i++) { // iter every picture's pixel
      for (int k = 0; k < INPUT_SIZE;
           k++) { // iter evey pic.'s INPUT_SIZE pixels
        img[k] = data.images[i * INPUT_SIZE + k] /
                 255.0f; // remap a picture's pixels form 0-255 to 0-1
        float *final_output = train();
      }
    }
    return 0;
  }
}
