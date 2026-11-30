#include <stdlib.h>

#include "struct.h"

PDATA* initPDATA(int n, int s, int k){

    PDATA* pdata = malloc(sizeof(PDATA));
    pdata->n = n;
    pdata->s = s;
    pdata->k = k;

    int** scenePerRole = malloc(sizeof(int*)*n);
    int* lenSPR = calloc(n, sizeof(int));

    for (int i = 0; i < n; i++){
        scenePerRole[i] = calloc(s, sizeof(int));
    }

    pdata->scenePerRole = scenePerRole;
    pdata->lenSPR = lenSPR;

    int** rolePerActor = malloc(sizeof(int*)*k);
    int* lenRPA = calloc(k, sizeof(int));

    for (int i = 0; i < k; i++){
        rolePerActor[i] = calloc(n, sizeof(int));
    }

    pdata->rolePerActor = rolePerActor;
    pdata->lenRPA;

    return pdata;
}
