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

void destroyPDATA(PDATA* pdata){
    free(pdata->lenRPA);
    free(pdata->lenSPR);

    for (int i = 0; i < pdata->k; i++){
        free(pdata->rolePerActor[i]);
    }

    free(pdata->rolePerActor);

    for (int i = 0; i < pdata->n; i++){
        free(pdata->scenePerRole[i]);
    }

    free(pdata->scenePerRole);

    free(pdata);
}

CDATA* initCastData(int k, int s){
    CDATA* cdata = malloc(sizeof(CDATA));

    int* actorCasted = calloc(k, sizeof(int));

    int** castMatrix = malloc(k*sizeof(int*));

    for (int i = 0 ; i < k ; i++){
        castMatrix[i] = calloc(s, sizeof(int));
    }

    *cdata = (CDATA) {k, s, actorCasted, castMatrix};

    return cdata;
}

void destroyCastData(CDATA* cdata){
    free(cdata->actorCasted);
    
    for (int i = 0 ; i < cdata->k ; i++){
        free(cdata->castMatrix[i]);
    }

    free(cdata->castMatrix);
    free(cdata);
}

int zeroIntersectScenes(int* scenes1, int* scenes2, int len1, int len2){
    int ptr1 = 0;
    int ptr2 = 0;

    while(ptr1 < len1 && ptr2 < len2){
        if(scenes1[ptr1]==scenes2[ptr2]){
            return 0;
        } else if(scenes1[ptr1]<scenes2[ptr2]){
            ptr1++;
        } else {
            ptr2++;
        }
    }

    return 1; 
}

void writecastRole(PDATA* pdata, CDATA* cdata, int actor, int role){
    int* scenes = pdata->scenePerRole[role-1];
    int nrScenes = pdata->lenSPR[role-1];
    
    for (int i = 0; i < nrScenes ; i++){
        cdata->castMatrix[actor-1][scenes[i]-1] = role;
    }
}

int castDivas(PDATA* pdata, CDATA* cdata){
    int success = 0;

    int* d1Roles = pdata->rolePerActor[0];
    int* d2Roles = pdata->rolePerActor[1];

    int d1r = 0;
    int d2r = 0;

    for(int i = 0; i < pdata->lenRPA[0] ; i++){
        d1r = d1Roles[i];

        for(int j = 0; j < pdata->lenRPA[1] ; j++){
            d2r = d2Roles[j];
            int valid = zeroIntersectScenes(pdata->scenePerRole[d1r], pdata->scenePerRole[d2r], pdata->lenSPR[d1r], pdata->lenSPR[d2r]);
            if (valid) {
                break;
            } else {
                d2r = 0;
            }
        }

        if(d2r != 0){
            success = 1;
            break;
        }
    }

    if(success){
        writecastRole(pdata, cdata, 1, d1r);
        writecastRole(pdata, cdata, 2, d2r);
    }

    // make roles visited

    return success;
}