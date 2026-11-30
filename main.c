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
  unsigned char *images, *labels; // the images' pixel data & their labels
  int nImages;                    // the number of the images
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

// n为image的总数量
void shuffle_data(unsigned char *images, unsigned char *labels, int nImages) {
  for (int i = nImages - 1; i > 0; i--) {  // i从nImages-1..1遍历
    int j = rand() % (i + 1);              // 从0..i的随机数作为j
    for (int k = 0; k < INPUT_SIZE; k++) { // 一个像素点一个像素点地交换
      // exchange the "[i * INPUT_SIZE + k]" "[j * INPUT_SIZE + k]"
      // 交换第i张和第j张照片
      unsigned char temp = images[i * INPUT_SIZE + k];
      images[i * INPUT_SIZE + k] = images[j * INPUT_SIZE + k];
      images[j * INPUT_SIZE + k] = temp;
    }
    // 交换第i张和第j张的label
    unsigned char temp = labels[i];
    labels[i] = labels[j];
    labels[j] = temp;
  }
}

// 向前传播
void forward(Layer *layer, float *input, float *output, int relu) {
  // 给这一层layer的output加上基础的偏置
  for (int i = 0; i < layer->output_size; i++) {
    output[i] = layer->biases[i];
  }

  // 遍历此层layer的input数据
  for (int j = 0; j < layer->input_size; j++) {
    float in_j = input[j];
    if (in_j == 0.0f) { // 若遇到像素值为0,结果恒为0,不处理
      continue;
    }
    // 获得该层对应行的权重数组,累积计算为一个output权重
    float *weight_row = &layer->weight[j * layer->output_size];
    // 计算该行总权重,收集为一个output权重
    for (int i = 0; i < layer->output_size; i++) {
      output[i] += in_j * weight_row[i];
    }
  }
}

// 训练神经网络的主函数
float *train(NetWork *net, float *input, int label, float lr) {
  static float final_output[OUTPUT_SIZE]; // 输出层最终输出
  float hidden_output[OUTPUT_SIZE];       // 隐藏层输出
  float output_grad[OUTPUT_SIZE] = {0},
        hidden_grad[HIDDEN_SIZE] = {0}; // 输出和隐藏层的梯度

  // 前向传播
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

  // randomly wash the data: shffle data
  shuffle_data(data.images, data.labels, data.nImages);

  // train_size:用来train的数据集比例;test_size:用来test的数据集比例
  int train_size = (int)(data.nImages * TRAIN_SPLIT);
  int test_size = data.nImages - train_size;

  // 开始 EPOCHS 个轮次的训练
  for (int epoch; epoch < EPOCHS; epoch++) {
    start = clock();
    shuffle_data(data.images, data.labels, train_size);
    float total_loss = 0;                    // 计算损失率
    for (int i = 0; i < train_size; i++) {   // 遍历每张图片
      for (int k = 0; k < INPUT_SIZE; k++) { // 遍历每张图片的INPUT_SIZE个像素
        img[k] = data.images[i * INPUT_SIZE + k] /
                 255.0f; // 把一个图片像素0-255映射到0-1

        float *final_output = train();
      }
    }
    return 0;
  }
}
