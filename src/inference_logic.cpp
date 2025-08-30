#include <cmath>
#include <cstdint>
#include <pgmspace.h>
#include <esp_heap_caps.h>  
#include "configuration.h"
#include "model_weights.h" 

inline float relu(float x)
 { 
    return x > 0 ? x : 0;
 }

inline float sigmoid(float x)
 { 
    return 1.0f / (1.0f + expf(-x)); 
}

inline float read_weight(const int8_t* arr, int idx, float scale, int zero_point) 
 {
    int8_t val = pgm_read_byte(&arr[idx]);
    return (float)(val - zero_point) * scale;
}

inline float read_bias(const int32_t* arr, int idx)
 {
    return (float)pgm_read_dword(&arr[idx]);
}

void conv2d(const float* input, int in_w, int in_h, int in_c,
            const int8_t* kernel, const int32_t* bias,
            int out_c, int kernel_size,
            float* output, float w_scale, int w_zero,
            int stride=1, int padding=0) 
{
    int out_w = (in_w - kernel_size + 2*padding) / stride + 1;
    int out_h = (in_h - kernel_size + 2*padding) / stride + 1;

    for (int oc = 0; oc < out_c; oc++)
     {
        float b = read_bias(bias, oc);
        for (int y = 0; y < out_h; y++)
         {
         for (int x = 0; x < out_w; x++)
          {
                float sum = b;
            for (int ky = 0; ky < kernel_size; ky++) 
            {
                  for (int kx = 0; kx < kernel_size; kx++)
                   {
                    for (int ic = 0; ic < in_c; ic++) 
                    {
                            int in_x = x*stride + kx;
                            int in_y = y*stride + ky;
                            int in_idx = (in_y*in_w + in_x)*in_c + ic;
                            int w_idx = ((ky*kernel_size + kx)*in_c + ic)*out_c + oc;
                            sum += input[in_idx] * read_weight(kernel, w_idx, w_scale, w_zero);
                        }
                    }
                }
                output[(y*out_w + x)*out_c + oc] = relu(sum);
            }
        }
    }
}

void maxpool2d(const float* input, int in_w, int in_h, int in_c,
               int pool_size, int stride,
               float* output) 
{
    int out_w = in_w / stride;
    int out_h = in_h / stride;

    for (int c = 0; c < in_c; c++) 
    {
        for (int y = 0; y < out_h; y++) 
        {
            for (int x = 0; x < out_w; x++)
             {
                float max_val = -1e9f;
                for (int py = 0; py < pool_size; py++)
                 {
                    for (int px = 0; px < pool_size; px++)
                     {
                        int in_x = x*stride + px;
                        int in_y = y*stride + py;
                        float v = input[(in_y*in_w + in_x)*in_c + c];
                        if (v > max_val) 
                        {
                         max_val = v;
                        }
                    }
                }
                output[(y*out_w + x)*in_c + c] = max_val;
            }
        }
    }
}

void dense(const float* input, int in_dim,
           const int8_t* weights, const int32_t* bias,
           int out_dim, float* output,
           float w_scale, int w_zero,
           bool apply_relu=false, bool apply_sigmoid=false) 
{
    for (int o = 0; o < out_dim; o++) 
    {
        float sum = read_bias(bias, o);
        for (int i = 0; i < in_dim; i++) 
        {
            sum += input[i] * read_weight(weights, i*out_dim + o, w_scale, w_zero);
        }
        if (apply_relu) output[o] = relu(sum);
        else if (apply_sigmoid) output[o] = sigmoid(sum);
        else output[o] = sum;
    }
}

float RunPersonDetection(float* input) 
{
    float* conv1_out  = (float*) heap_caps_malloc(126*126*16*sizeof(float), MALLOC_CAP_SPIRAM);
    float* pool1_out  = (float*) heap_caps_malloc(63*63*16*sizeof(float), MALLOC_CAP_SPIRAM);
    float* conv2_out  = (float*) heap_caps_malloc(61*61*32*sizeof(float), MALLOC_CAP_SPIRAM);
    float* pool2_out  = (float*) heap_caps_malloc(30*30*32*sizeof(float), MALLOC_CAP_SPIRAM);
    float* flat_out   = (float*) heap_caps_malloc(30*30*32*sizeof(float), MALLOC_CAP_SPIRAM);
    float* dense1_out = (float*) heap_caps_malloc(8*sizeof(float), MALLOC_CAP_SPIRAM);
    float* dense2_out = (float*) heap_caps_malloc(1*sizeof(float), MALLOC_CAP_SPIRAM);

    conv2d(input, 128,128,3, conv2d_weights, conv2d_bias, 16, 3, conv1_out,
           conv2d_w_scale, conv2d_w_zero_point);
    maxpool2d(conv1_out, 126,126,16, 2,2, pool1_out);

    heap_caps_free(conv1_out);

    conv2d(pool1_out, 63,63,16, conv2d_1_weights, conv2d_1_bias, 32, 3, conv2_out,
           conv2d_1_w_scale, conv2d_1_w_zero_point);
    heap_caps_free(pool1_out);

    maxpool2d(conv2_out, 61,61,32, 2,2, pool2_out);
    heap_caps_free(conv2_out);

    for (int i=0; i<30*30*32; i++) 
        flat_out[i] = pool2_out[i];
    heap_caps_free(pool2_out);

    dense(flat_out, 30*30*32, dense_weights, dense_bias, 8, dense1_out,
          dense_w_scale, dense_w_zero_point, true);
    heap_caps_free(flat_out);

    dense(dense1_out, 8, dense_1_weights, dense_1_bias, 1, dense2_out,
          dense_1_w_scale, dense_1_w_zero_point, false, true);
    heap_caps_free(dense1_out);

    float result = dense2_out[0];
    heap_caps_free(dense2_out);

    return result;
}
