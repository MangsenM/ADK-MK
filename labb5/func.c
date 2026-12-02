#include <stdlib.h>
#include <stdio.h>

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
    pdata->lenRPA = lenRPA;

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

    int* roleCasted = calloc(s, sizeof(int));

    int** castMatrix = malloc(k*sizeof(int*));

    for (int i = 0 ; i < k ; i++){
        castMatrix[i] = calloc(s, sizeof(int));
    }

    *cdata = (CDATA) {k, s, roleCasted, castMatrix};

    return cdata;
}

void destroyCDATA(CDATA* cdata){
    free(cdata->roleCasted);
    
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

void writeCastRole(PDATA* pdata, CDATA* cdata, int actor, int role){
    int* scenes = pdata->scenePerRole[role-1];
    int nrScenes = pdata->lenSPR[role-1];

    cdata->roleCasted[role-1] = actor;
    
    for (int i = 0; i < nrScenes ; i++){
        cdata->castMatrix[actor-1][scenes[i]-1] = role;
    }
}

int firstCastDivas(PDATA* pdata, CDATA* cdata){
    int success = 0;

    int* d1Roles = pdata->rolePerActor[0];
    int* d2Roles = pdata->rolePerActor[1];

    int d1r = 0;
    int d2r = 0;

    for(int i = 0; i < pdata->lenRPA[0] ; i++){
        d1r = d1Roles[i];

        for(int j = 0; j < pdata->lenRPA[1] ; j++){
            d2r = d2Roles[j];
            int valid = zeroIntersectScenes(pdata->scenePerRole[d1r-1], pdata->scenePerRole[d2r-1], pdata->lenSPR[d1r-1], pdata->lenSPR[d2r-1]);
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
        writeCastRole(pdata, cdata, 1, d1r);
        writeCastRole(pdata, cdata, 2, d2r);
    }

    return success;
}

int possibleCast(PDATA* pdata, CDATA* cdata, int actor, int role){
    int* scenes = pdata->scenePerRole[role-1];
    int nrScenes = pdata->lenSPR[role-1];

    for(int i = 0 ; i < nrScenes ; i++){
        if(cdata->castMatrix[actor-1][scenes[i]-1] != 0){
            return 0;
        }
    }

    return 1;
}

void castDivas(PDATA* pdata, CDATA* cdata){
    for(int diva = 1; diva <= 2 ; diva++){
        int* pRoles = pdata->rolePerActor[diva-1];
        int nrRoles = pdata->lenRPA[diva-1];

        for(int i = 0 ; i < nrRoles ; i++){
            if (possibleCast(pdata,cdata,1,pRoles[i]) && possibleCast(pdata,cdata,2,pRoles[i]) && cdata->roleCasted[pRoles[i]-1] == 0){
                writeCastRole(pdata,cdata,diva,pRoles[i]);
            }
        } 
    }
}

void castActors(PDATA* pdata, CDATA* cdata){
    for(int actor = 3 ; actor <= pdata->k ; actor++){
        int nrRoles = pdata->lenRPA[actor-1];

        for(int i = 0 ; i < nrRoles ; i++){
            int role = pdata->rolePerActor[actor-1][i];

            if(cdata->roleCasted[role-1] == 0 && possibleCast(pdata,cdata,actor,role)){
                writeCastRole(pdata,cdata,actor,role);
            }
        }
    }
}



void printArray(int* array, int length){
    
    printf("[%d", *array);

    for (int i = 1 ; i < length ; i++){
        printf(", %d", array[i]);
    }

    printf("]\n");
}

void printMatrix(int** m, int row, int col){
    for(int i = 0 ; i < row ; i++){
        printArray(m[i], col);
    }
}