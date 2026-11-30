#ifndef STRUCT_H
#define STRUCT_H

typedef struct {
    int n;
    int s;
    int k;
    int** scenePerRole;
    int* lenSPR;
    int** rolePerActor;
    int* lenRPA;
} PDATA ;

PDATA* initPDATA(int n, int s, int k);

#endif