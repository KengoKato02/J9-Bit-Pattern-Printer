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
*/

#include <stdlib.h>
#include <stdio.h>

int main(void) {
 float test_float = 99999999999999999.98127392837593847502384750932847590328475093284750982370458;
 size_t temp_foo = sizeof(test_float);
 printf("%zu\n", temp_foo);

 // return 0; // Exit code: success
}
