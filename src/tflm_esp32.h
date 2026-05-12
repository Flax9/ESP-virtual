#ifndef ELOQUENT_TFLM_ESP32_H
#define ELOQUENT_TFLM_ESP32_H
#define ELOQUENT_TFLM

#include "tensorflow/lite/micro/micro_mutable_op_resolver.h"
#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/micro/system_setup.h"
#include "tensorflow/lite/schema/schema_generated.h"
#include "tensorflow/lite/micro/micro_error_reporter.h" // <-- Tambahan 1: Memanggil Error Reporter

using tflite::Model;
using tflite::MicroMutableOpResolver;
using tflite::MicroInterpreter;

namespace eloq {
    namespace tf {
        template<uint8_t numOps>
        MicroInterpreter* newInterpreter(MicroMutableOpResolver<numOps> *resolver, const Model *model, uint8_t* arena, size_t tensorArenaSize) {
            
            // <-- Tambahan 2: Membuat objek Error Reporter
            static tflite::MicroErrorReporter micro_error_reporter; 
            
            // <-- Tambahan 3: Melengkapi parameter menjadi 7 bagian (3 parameter terakhir ditambahkan)
            return new MicroInterpreter(model, *resolver, arena, tensorArenaSize, &micro_error_reporter, nullptr, nullptr);
        }
    }
}

#endif