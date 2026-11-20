#pragma once

typedef struct IntVector {
    int capacity;
    int length;
    int* data;
} IntVector;

IntVector NewIntVector(int len);
int Get(IntVector vec, int index);
void PushBack(IntVector* vec, int n);
int PopBack(IntVector* vec);
int Insert(IntVector* vec, int index, int n);
int Remove(IntVector* vec, int index);
void FreeIntVector(IntVector* vec);