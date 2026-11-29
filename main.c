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

// a layer in 全连接(dense)层
// *weight_momentum: 权重的动量(速度)缓存(用于优化器)
// *weight: 权重矩阵(二维动态数组)
// *biases: 偏置矩阵
// *bias_momentum: 偏置矩阵的动量(速度)缓存(用于优化器)
typedef struct {
  float *weight, *biases, *weight_momentum, *bias_momentum;
  int input_size, output_size;
} Layer;

// Network由hidden Layer和output Layer组成
typedef struct {
  Layer hidden, output;
} NetWork;

// InputData for training & distinguish
typedef struct {
  unsigned char *images, *label; // the images' pixel data & their labels
  int nImages;                   // the number of the images
} InputData;

// TODO: 多加几层神经网络,用参数控制,观察效果
// 初始化前馈神经网络的一个Layer
// Layer:hidden层和output层,
// in_size:输入的神经元个数(输入的数据的维度),
// out_size:输出的数据的维度
void init_layer(Layer *layer, int in_size, int out_size) {
  int n = in_size * out_size;
  float scale = sqrtf(2.0f / in_size);

  layer->input_size = in_size;
  layer->output_size = out_size;
  layer->weight = malloc(n * sizeof(float));       // 权重矩阵初始化,脏数据
  layer->biases = calloc(out_size, sizeof(float)); // 偏置矩阵初始化为0
  layer->weight_momentum =
      calloc(n, sizeof(float)); // 权重矩阵动量缓存矩阵(用于算法优化)
  layer->bias_momentum =
      calloc(out_size, sizeof(float)); // 偏置矩阵动量缓存矩阵(用于算法优化)

  // 给权重矩阵初始化权重
  // 目标是信号在前向传播时不消失,也不爆炸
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

  fread(&cols, sizeof(int), 1, file);
  fread(&rows, sizeof(int), 1, file);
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

void shuffle_data(unsigned char *images, unsigned char *labels, int n) {

}

int main() {
  NetWork net;          // create a net(hidden layer + output layer)
  InputData data = {0}; // the input data as Train data(?), target objects(?)
  float learning_rate = LEARNING_RATE; // set learnig_rate
  clock_t start, end;
  double cpu_time_used;

  srand(time(
      NULL)); // use time as seed to Generate Radom numbers(use rand() later)

  // init the 'hidden' & 'output' layers
  init_layer(&net.hidden, INPUT_SIZE, HIDDEN_SIZE);
  init_layer(&net.output, HIDDEN_SIZE, OUTPUT_SIZE);

  // read the mnist images
  read_mnist_images(TRAIN_IMG_PATH, &data.images, &data.nImages);
  read_mnist_labels(TRAIN_LBL_PATH, &data.label, &data.nImages);

  return 0;
}
