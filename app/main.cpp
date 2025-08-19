#include <memory>
#include <iostream>
#include <cmath>

/**
 * @brief Decodes a 10-bit signed integer (Two's Complement, -512 to 511)
 * into a float within the range of -89.9 to +90.
 *
 * @param ten_bit_signed_value The 10-bit signed integer value (-512 to 511).
 * @return float The decoded float value in the range -89.9 to +90.
 */

float decode_10bit_signed_to_float(int ten_bit_signed_value) {
    // Define the valid input range for a 10-bit two's complement integer
    const int input_min_signed = -512;
    const int input_max_signed = 511;

    // Input validation
    if (ten_bit_signed_value < input_min_signed || ten_bit_signed_value > input_max_signed) {
        fprintf(stderr, "Error: Input value %d is out of range for a 10-bit two's complement integer (%d to %d).\n",
                ten_bit_signed_value, input_min_signed, input_max_signed);
        // Returning NAN (Not A Number) is a common way to indicate an invalid result
        // for floating-point operations. Requires <math.h>
        return NAN; 
    }

    // Define the desired output float range
    const float output_min = -90.0f; //swap to -90.0f
    const float output_max = 89.9f;  //swap to 89.9f

    // Calculate the range widths (using float for precision)
    float input_range = (float)input_max_signed - (float)input_min_signed; // 511 - (-512) = 1023.0
    float output_range = output_max - output_min;                         // 90.0 - (-89.9) = 179.9

    // Perform the linear scaling
    // (input - input_min) / input_range maps input to a 0-1 range
    // Then scale this 0-1 range to the output range and shift by output_min
    float decoded_float = output_min + ((float)ten_bit_signed_value - input_min_signed) / input_range * output_range;
    
    return decoded_float;
}


int main()
{

    std::cout << "Hello World" << "\n";



     float decoded_value;

    // --- Test Cases ---

    // Minimum input value (-512) should map to output_min (-89.9)
    // int test_value_min = -512;
    int test_value_min = 0x200;
    decoded_value = decode_10bit_signed_to_float(test_value_min);
    printf("10-bit signed value: %d -> Decoded float: %.6f\n", test_value_min, decoded_value); // Expected: -89.900000

    // Maximum input value (511) should map to output_max (90.0)
    int test_value_max = 511;
    decoded_value = decode_10bit_signed_to_float(test_value_max);
    printf("10-bit signed value: %d -> Decoded float: %.6f\n", test_value_max, decoded_value); // Expected: 90.000000

    // Zero input should map to somewhere in the middle (just slightly above mid-point of output range)
    int test_value_zero = 0;
    decoded_value = decode_10bit_signed_to_float(test_value_zero);
    printf("10-bit signed value: %d -> Decoded float: %.6f\n", test_value_zero, decoded_value); 
    // Calculation: -89.9 + (0 - (-512)) / 1023.0 * 179.9
    //             -89.9 + 512.0 / 1023.0 * 179.9
    //             -89.9 + 0.500488758 * 179.9
    //             -89.9 + 89.937920
    //             0.037920


     // A positive value
    int positive_value = 255;
    decoded_value = decode_10bit_signed_to_float(positive_value);
    printf("10-bit signed value: %d -> Decoded float: %.6f\n", positive_value, decoded_value);

    // A negative value
    int negative_value = -256;
    decoded_value = decode_10bit_signed_to_float(negative_value);
    printf("10-bit signed value: %d -> Decoded float: %.6f\n", negative_value, decoded_value);

    // Test with an invalid value (too low)
    int invalid_value_low = -513;
    decoded_value = decode_10bit_signed_to_float(invalid_value_low);
    // if (isnan(decoded_value)) { // Check if the result is NAN
    //     printf("10-bit signed value: %d -> Decoded float: NAN (Error case)\n", invalid_value_low);
    // }

    // Test with an invalid value (too high)
    int invalid_value_high = 512;
    decoded_value = decode_10bit_signed_to_float(invalid_value_high);
    // if (isnan(decoded_value)) {
    //     printf("10-bit signed value: %d -> Decoded float: NAN (Error case)\n", invalid_value_high);
    // }

    return 0;
}