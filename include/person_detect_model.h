#ifndef PERSON_DETECT_MODEL_DATA_H_
#define PERSON_DETECT_MODEL_DATA_H_
#include "model_parameters.h"
// This array holds the model converted into a C byte array.
// Replace with your own .tflite → xxd -i person_detect.tflite > person_detect_model_data.h
extern const unsigned char person_detect_tflite[];
extern const int person_detect_tflite_len;

#endif // PERSON_DETECT_MODEL_DATA_H_
