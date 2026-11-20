#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <stdint.h>
#include "dynarray.h"

IntVector NewIntVector(int len) {
    IntVector vec = { 0 };

    if (len <= 0 || (size_t)len > SIZE_MAX / sizeof(int))
        return vec;

    vec.data = calloc((size_t)len, sizeof(int));

    if (vec.data == NULL)
        return vec;

    vec.capacity = len;
    vec.length = len;

    return vec;
}

int acquire_space(IntVector* vec) {
    if (vec->capacity > INT_MAX / 2)
        return 0;

    int new_capacity = vec->capacity == 0
        ? 1 : vec->capacity * 2;

    if ((size_t)new_capacity > SIZE_MAX / sizeof(int))
        return 0;

    int* temp = realloc(vec->data,
        (size_t)new_capacity * sizeof(int));

    if (temp == NULL)
        return 0;

    vec->data = temp;
    vec->capacity = new_capacity;

    return 1;
}

int Get(IntVector vec, int index) {
    if (index < 0 || index >= vec.length) {
        fprintf(stderr, "Index out of bounds\n");
        abort();
    }

    return vec.data[index];
}

void PushBack(IntVector* vec, int n) {
    if (vec->length == vec->capacity)
        if (!acquire_space(vec))
            abort();

    vec->data[vec->length] = n;
    vec->length++;
}

int PopBack(IntVector* vec) {
    if (vec->length == 0) {
        fprintf(stderr, "Vector is empty\n");
        abort();
    }

    vec->length--;

    return vec->data[vec->length];
}

int Insert(IntVector* vec, int index, int n) {
    if (index < 0 || index > vec->length)
        return 0;

    if (vec->length == vec->capacity)
        if (!acquire_space(vec))
            abort();

    for (int i = vec->length; i > index; i--) {
        vec->data[i] = vec->data[i - 1];
    }

    vec->data[index] = n;
    vec->length++;

    return 1;
}

int Remove(IntVector* vec, int index) {
    if (index < 0 || index >= vec->length)
        return 0;

    for (int i = index; i < vec->length - 1; i++) {
        vec->data[i] = vec->data[i + 1];
    }

    vec->length--;

    return 1;
}

void FreeIntVector(IntVector* vec) {
    free(vec->data);

    vec->data = NULL;
    vec->length = 0;
    vec->capacity = 0;
}