#include<stdio.h>
#include<stdint.h>


uint32_t toOneByMask(uint32_t a, uint32_t mask) {
  return a | mask;
}

uint32_t toZeroByMask(uint32_t a, uint32_t mask) {
  return a & ~mask;
}

uint32_t invertByMask(uint32_t a, uint32_t mask) {
  return a ^ mask;
}

uint32_t shiftLeft(uint32_t a, uint32_t count) {
  return a << count;
}

uint32_t shiftRight(uint32_t a, uint32_t count) {
  return a >> count;
}

uint32_t rotateLeft(uint32_t a, uint32_t count, uint32_t bitSize) {
  switch (bitSize)
  {
  case 8:
    return (uint8_t) (a << count) | (a >> (bitSize - count));
  case 16:
    return (uint16_t) (a << count) | (a >> (bitSize - count)); 
  case 32:
    return (uint32_t) (a << count) | (a >> (bitSize - count));
  }
}

uint32_t rotateRight(uint32_t a, uint32_t count, uint32_t bitSize) {
  switch (bitSize)
  {
  case 8:
    return (uint8_t) (a >> count) | (uint8_t) (a << (bitSize - count));
  case 16:
    return (uint16_t) (a >> count) | (uint16_t) (a << (bitSize - count)); 
  case 32:
    return (uint32_t) (a >> count) | (uint32_t) (a << (bitSize - count));
  }
}

int main() {
  uint32_t res;

  res = toOneByMask(0b00000000, 0b00000001);
  printf("To One By Mask: %d %x\n", res, res);

  res = toZeroByMask(0b00000001, 0b00000001);
  printf("To Zero By Mask: %d %x\n", res, res);

  res = invertByMask(0b00000001, 0b00000001);
  printf("Invert By Mask: %d %x\n", res, res);

  res = shiftLeft(0b00000001, 1);
  printf("Shift Left: %d %x\n", res, res);  

  res = shiftRight(0b00000010, 1);
  printf("Shift Right: %d %x\n", res, res);

  res = rotateLeft(0b10000000, 1, 8);
  printf("Rotate Left: %d %x\n", res, res);

  res = rotateRight(0b10000000, 1, 8);
  printf("Rotate Right: %d %x\n", res, res);

  return 0;
}
