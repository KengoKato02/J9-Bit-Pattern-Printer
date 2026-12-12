/*
J9 - Bit Pattern Printer
Author: KATO Kengo (加藤健吾)
Date: 11/12/2026

The purpose of this program is to answer question J9 in Appendix J of 
"Computer Architecture" by __ et al.

In my document write up I have walked through the manual conversion from
floats to binary to bit representation between both 32 point single 
precision and 64 bit double precision, which we was done by hand. 

Eg. 5.75 -> 101.11(base 2) -> 1.0111(base 2) x 2^2
Exponential Bias over Single Precision states: e + 127 = 2 + 127 = 129
Binary Conversion: 129 = 128 + 1 = 10000001(base 2)
With s = 0 for positive sign, f = 0111, and e = 2 we saw how to obtain the 
32-bit single precision format which comes down to:
0 | 0111000 | 10000001000000000000000

The purpose of my program here is to demonstrate this using C programmatically
by answering question J.9: "Write a program that prints out the bit patterns used to represent
floating-point numbers on your favorite computer. What bit pattern is used for
NaN?""
*/

#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <math.h>
#include <stddef.h>


// Function to simply loop over each byte and print the 
void print_object_bits(const void *object, size_t byte_count)
{
 // const signed char *single_precision_bytes = object;     // signed uses -127 to 127
 const unsigned char *bytes = object;   // unsigned uses 0 to 255

 for (size_t i = 0; i < byte_count; ++i) {
  // TODO: Loop over the bytes in the passed object and extract each bit

  // We have 8 bits in 1 byte. E.g. 32-bits SP -> 4 bytes of 8 bits each
  // CHAR_BIT is from <limits.h> gives us the number of bits in one C byte.
  for (int bit = CHAR_BIT - 1; bit >= 0; --bit) {
   unsigned int bit_value = (bytes[i] >> bit) & 1u;

   if (bit_value == 0){
    putchar('0');
   } else {
    putchar('1');
   }
  }
  
  
 }

 putchar('\n');
}

int main(void){
 float single_precision = 5.75f;   // 32-bits
 double double_precision = 5.75;   // 64-bits
 float not_number = NAN;           // 32-bits NaN

 printf("float (%zu bytes): ", sizeof single_precision);
 print_object_bits(&single_precision, sizeof single_precision);

 printf("double (%zu bytes): ", sizeof double_precision);
 print_object_bits(&double_precision, sizeof double_precision);

 printf("NaN (%zu bytes): ", sizeof not_number);
 print_object_bits(&not_number, sizeof not_number);

 return 0;
}
