# Binary representation (coursework, 2024)

Prints the bits of a `char` and a `long double`, then reverses a range of bits in the number.
Bit 1 is the least significant bit. The size of `long double` depends on the compiler.

```sh
g++ -std=c++17 binary-representation.cpp -o bits
./bits
```

Enter a character, a number, the highest bit position and the number of bits to reverse.
