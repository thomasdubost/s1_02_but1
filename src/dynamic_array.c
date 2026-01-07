#include "dynamic_array.h"
#include <string.h>

DynamicArray *dynamicArrayCreate(size_t element_size, int initial_capacity)
{
    DynamicArray *array = malloc(sizeof(DynamicArray));
    if (array == NULL)
    {
        return NULL;
    }
    array->data = malloc(element_size * initial_capacity);
    if (array->data == NULL)
    {
        free(array);
        return NULL;
    }
    array->size = 0;
    array->capacity = initial_capacity;
    array->element_size = element_size;
    return array;
}

void dynamicArrayDestroy(DynamicArray *array)
{
    if (array != NULL)
    {
        free(array->data);
        free(array);
    }
}

void dynamicArrayAdd(DynamicArray *array, void *element)
{
    if (array == NULL || element == NULL)
    {
        return;
    }
    if (array->size == array->capacity)
    {
        array->capacity *= 2;
        void *new_data = realloc(array->data, array->capacity * array->element_size);
        if (new_data == NULL)
        {
            return;
        }
        array->data = new_data;
    }
    memcpy((char *)array->data + array->size * array->element_size, element, array->element_size);
    array->size++;
}

void *dynamicArrayGet(DynamicArray *array, int index)
{
    if (array == NULL || index < 0 || index >= array->size)
    {
        return NULL;
    }
    return (char *)array->data + index * array->element_size;
}

void dynamicArrayRemoveLast(DynamicArray *array)
{
    if (array != NULL && array->size > 0)
    {
        array->size--;
    }
}

int dynamicArraySize(DynamicArray *array)
{
    if (array == NULL)
    {
        return 0;
    }
    return array->size;
}
