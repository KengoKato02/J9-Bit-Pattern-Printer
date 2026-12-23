/*
J9 - Bit Pattern Printer
Author: KATO Kengo (加藤健吾)
Date: 11/12/2026

The purpose of this program is to answer question J9 in Appendix J of 
"Computer Architecture" by __ et al.

Eg. 5.75 -> 101.11(base 2) -> 1.0111(base 2) x 2^2
Exponential Bias over Single Precision states: e + 127 = 2 + 127 = 129
Binary Conversion: 129 = 128 + 1 = 10000001(base 2)
With s = 0 for positive sign, f = 0111, and e = 2 we saw how to obtain the 
32-bit single precision format which comes down to:
0 | 10000001 | 01110000000000000000000

J.9 states: "Write a program that prints out the bit patterns used to represent
floating-point numbers on your favorite computer. What bit pattern is used for
NaN?"
*/

#include <math.h>
#include <stdint.h>
#include <stdio.h>

// Type Casting for float to bits conversion
uint64_t float_to_u64(float x)
{
 uint32_t *p;
 p = (uint32_t *)(&x);
 return (uint64_t)*p;
}

uint64_t double_to_u64(double x)
{
 uint64_t *p;
 p = (uint64_t *)(&x);
 return *p;
}

// Print sign | exponent | fraction, starting with the most significant bit.
static void print_bits(uint64_t bits, int width, int fraction_bits)
{
 // Bit positions start at 0, so the sign bit is 31 for float or 63 for double.
 for (int i = width - 1; i >= 0; --i) {
  // Shift bit i to position 0, then mask off every other bit with 1u.
  // The conditional operator chooses which character to print.
  putchar(((bits >> i) & 1u) ? '1' : '0');

  // Separate the fields after the sign and after the last exponent bit.
  // For float, bit 23 ends the exponent and bits 22 through 0 are the fraction.
  if (i == width - 1) {
   printf("    | ");
  } else if (i == fraction_bits) {
   printf(width == 32 ? "    | " : " | ");
  }
 }

 putchar('\n');
}

void print_single_precision_bit_pattern(float x)
{
 uint32_t bits = (uint32_t)float_to_u64(x);
 printf("float  | %-5g | ", x);
 print_bits(bits, 32, 23);
}

void print_double_precision_bit_pattern(double x)
{
 uint64_t bits = double_to_u64(x);
 printf("double | %-5g | ", x);
 print_bits(bits, 64, 52);
}

int main(void)
{
 puts("Type   | Value | Sign | Exponent    | Fraction");
 print_single_precision_bit_pattern(5.75f);
 print_double_precision_bit_pattern(5.75);
 print_single_precision_bit_pattern(NAN);
 print_double_precision_bit_pattern(NAN);
}
