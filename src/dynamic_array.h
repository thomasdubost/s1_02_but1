#pragma once
#include <stdlib.h>

typedef struct
{
    void *data;
    int size;
    int capacity;
    size_t element_size;
} DynamicArray;

DynamicArray *dynamicArrayCreate(size_t element_size, int initial_capacity);

void dynamicArrayDestroy(DynamicArray *array);

void dynamicArrayAdd(DynamicArray *array, void *element);

void *dynamicArrayGet(DynamicArray *array, int index);

void dynamicArrayRemoveLast(DynamicArray *array);

int dynamicArraySize(DynamicArray *array);
