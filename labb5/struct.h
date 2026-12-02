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

typedef struct {
    int k;
    int s;
    int* roleCasted;
    int** castMatrix;
} CDATA ;

PDATA* initPDATA(int n, int s, int k);
void destroyPDATA(PDATA* pdata);
CDATA* initCastData(int k, int s);
void destroyCDATA(CDATA* cdata);
int zeroIntersectScenes(int* scenes1, int* scenes2, int len1, int len2);
void writeCastRole(PDATA* pdata, CDATA* cdata, int actor, int role);
int firstCastDivas(PDATA* pdata, CDATA* cdata);
int possibleCast(PDATA* pdata, CDATA* cdata, int actor, int role);
void castDivas(PDATA* pdata, CDATA* cdata);
void castActors(PDATA* pdata, CDATA* cdata);

void printArray(int* array, int length);
void printMatrix(int** m, int row, int col);

#endif