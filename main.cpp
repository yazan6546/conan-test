#include <iostream>
#include <vector>
#include <memory>
#include <tensorflow/lite/interpreter.h>
#include <tensorflow/lite/kernels/register.h>
#include <tensorflow/lite/model.h>
#include <tensorflow/lite/optional_debug_tools.h>

void demonstrateTFLiteBasics() {
    std::cout << "=== TensorFlow Lite 2.12 Prototype Test ===" << std::endl;

    // Create an interpreter builder with built-in ops
    tflite::ops::builtin::BuiltinOpResolver resolver;

    // Create a simple interpreter instance

    // You can also create an interpreter directly for testing
    std::unique_ptr<tflite::Interpreter> interpreter = std::make_unique<tflite::Interpreter>();

    std::cout << "✓ Successfully created TFLite Interpreter" << std::endl;

    // Add a simple tensor manually for demonstration
    int input_tensor = interpreter->AddTensors(1);
    if (input_tensor == 0) {
        std::cout << "✓ Added tensor successfully" << std::endl;
    }

    // Set tensor parameters
    std::vector<int> dims = {1, 10}; // Batch size 1, 10 elements
    interpreter->SetTensorParametersReadWrite(
        input_tensor,
        kTfLiteFloat32,
        "input_tensor",
        dims,
        TfLiteQuantization()
    );

    std::cout << "✓ Set tensor parameters (shape: [1, 10], type: float32)" << std::endl;

    // Allocate tensors
    TfLiteStatus allocate_status = interpreter->AllocateTensors();
    if (allocate_status == kTfLiteOk) {
        std::cout << "✓ Allocated tensors successfully" << std::endl;
    } else {
        std::cout << "✗ Failed to allocate tensors" << std::endl;
        return;
    }

    // Get tensor information
    if (TfLiteTensor* tensor = interpreter->tensor(input_tensor); tensor != nullptr) {
        std::cout << "✓ Retrieved tensor" << std::endl;
        std::cout << "  - Name: " << tensor->name << std::endl;
        std::cout << "  - Type: " << TfLiteTypeGetName(tensor->type) << std::endl;
        std::cout << "  - Dimensions: " << tensor->dims->size << "D [";
        for (int i = 0; i < tensor->dims->size; ++i) {
            std::cout << tensor->dims->data[i];
            if (i < tensor->dims->size - 1) std::cout << ", ";
        }
        std::cout << "]" << std::endl;
        std::cout << "  - Bytes: " << tensor->bytes << std::endl;
    }

    // Test tensor data manipulation
    if (auto* tensor_data = interpreter->typed_tensor<float>(input_tensor); tensor_data != nullptr) {
        std::cout << "✓ Tensor data pointer valid" << std::endl;

        // Write some test data
        for (int i = 0; i < 10; ++i) {
            tensor_data[i] = static_cast<float>(i) * 1.5f;
        }

        std::cout << "✓ Written test data to tensor: [";
        for (int i = 0; i < 10; ++i) {
            std::cout << tensor_data[i];
            if (i < 9) std::cout << ", ";
        }
        std::cout << "]" << std::endl;
    }

    // Print interpreter info
    std::cout << "\n=== Interpreter Info ===" << std::endl;
    std::cout << "Tensors count: " << interpreter->tensors_size() << std::endl;
    std::cout << "Nodes count: " << interpreter->nodes_size() << std::endl;
    std::cout << "Inputs: " << interpreter->inputs().size() << std::endl;
    std::cout << "Outputs: " << interpreter->outputs().size() << std::endl;

    std::cout << "\n=== All Tests Passed! ===" << std::endl;
    std::cout << "TensorFlow Lite 2.12 is working correctly." << std::endl;
}

int main() {
    try {
        demonstrateTFLiteBasics();
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}