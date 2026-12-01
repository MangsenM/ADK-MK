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
    int* actorCasted; 
    int** castMatrix;
} CDATA ;

PDATA* initPDATA(int n, int s, int k);
void destroyPDATA(PDATA* pdata);
CDATA* initCastData(int k, int s);
void destroyCastData(CDATA* cdata);
int zeroIntersectScenes(int* scenes1, int* scenes2, int len1, int len2);
void writecastRole(PDATA* pdata, CDATA* cdata, int actor, int role);
int castDivas(PDATA* pdata, CDATA* cdata);

#endif