#include<stdio.h>
#include<stdarg.h>
#include<stdlib.h>
#include<time.h>
#include<math.h>
#include "ARMCM3.h"


int fputc(int ch, FILE *f)
{
    ITM_SendChar(ch);
    return ch;
}

int printArray(int length, int* arr) {
  printf("Array: ");
  for (int i = 0; i < length; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
  return 0;
}

int* getRandomArray(int length) {
  srand(time(NULL));
  
  int* arr = malloc(length * sizeof(int));

  for (int i = 0; i < length; i++) {
    arr[i] = rand() % 100;
  }
  return arr;
}

float averageVarArg(int count, ...) {
  va_list args;
  va_start(args, count);

  int sum = 0;

  for (int i = 0; i < count; i++) {
    sum += va_arg(args, int);;
  }

  va_end(args);
  return (float) sum / count;
}

double avr(char* types, ...)
{
    unsigned int u;
    int i;
    short s;
    float f;
    double d;

    double sum = 0;
    int length = 0;

    va_list list;
    va_start(list, types);

    for (char *c = types; *c; c++)
    {
        length++;

        switch (*c)
        {
            case 'u':
                u = va_arg(list, unsigned int);
                sum += u;
                break;

            case 'i':
                i = va_arg(list, int);
                sum += i;
                break;

            case 's':
                s = (short)va_arg(list, int);
                sum += s;
                break;

            case 'f':
                f = (float)va_arg(list, double);
                sum += f;
                break;

            case 'd':
                d = va_arg(list, double);
                sum += d;
                break;
        }
    }

    va_end(list);

    return length ? sum / length : 0;
}

float averagePtr(int length, int* arr) {
  int sum = 0;

  for (int i = 0; i < length; i++) {
    sum += arr[i];
  }

  return (float) sum / length;
}

float arithmeticExpression(float x, float y, float z) {
  float numenator = 1 + log(fabs(x+z));
  float denominator = fabs( sqrt(x) - 2*y/(1+pow(x, 2)*pow(y, 2)) );
  return numenator / denominator * z; 
}

float passValuesToExpr(float x, float y, float z, float (*arithmeticExpression)(float, float, float)) {
  return arithmeticExpression(x, y, z);
}

int arraysPtrsTest() {
  int arr1[] = {0, 1, 2, 3, 4, 5, 6, 7, 8 , 9};
  int arr2[] = {0, 1, 2, 3, 4, 5, 6, 7, 8 , 9};

  printf("%p\n", &arr1);
  printf("%p\n", &arr2);
  printf("%td\n", (char*)&arr1[10] - (char*)&arr2[0]);
  
  printf("\nBefore:\n");
  printArray(10, &arr1[0]);
  printArray(10, &arr2[0]);

  arr2[12] = 999;

  printf("\nAfter:\n");
  printArray(10, &arr1[0]);
  printArray(10, &arr2[0]);

  int* arrPtr = &arr2[9];
  arr2[*arrPtr+3] = 666; 
  printArray(10, &arr1[0]);
  return 0;
}

int main() {
  int* arr = getRandomArray(10);

  printArray(10, arr);
  printf("Average by vararg: %.1f\n", averageVarArg(10, arr[0], arr[1], arr[2], arr[3], arr[4], arr[5], arr[6], arr[7], arr[8], arr[9]));
  printf("Average by pointer: %.1f\n", averagePtr(10, arr));
	printf("Average by vararg: %.1f\n", avr("uisfd", 1u, 1, (short) 1, 1.0f, 1.0) );

  free(arr);

  float (*expr)(float, float, float) = arithmeticExpression;

  printf("Arithmetic expression: %.1f\n", passValuesToExpr(1, 4, 8, expr));

  printf("\nPointers test: \n");
  arraysPtrsTest();

  return 0;
}