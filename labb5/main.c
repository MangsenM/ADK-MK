#include <stdio.h>

#include "struct.h"

PDATA* readProblem(){
    int n, s, k;
    scanf("%d%d%d", &n, &s, &k);

    PDATA* pdata = initPDATA(n, s, k);

    for(int role = 1 ; role <= n ; role++){
        int a;
        scanf("%d", &a);
        for(int i = 0 ; i < a ; i++){
            int actor;
            scanf("%d", &actor);
            pdata->rolePerActor[actor-1][pdata->lenRPA[actor-1]++] = role;
        }
    }

    for(int scene = 1 ; scene <= s ; scene++){
        int a;
        scanf("%d", &a);
        for(int i = 0 ; i < a ; i++){
            int role;
            scanf("%d", &role);
            pdata->scenePerRole[role-1][pdata->lenSPR[role-1]++] = scene;
        }
    }

    return pdata;
}

int main(){
    PDATA* pdata = readProblem();
    CDATA* cdata = initCastData(pdata->k, pdata->s);

    printf("role per actor: \n");
    printMatrix(pdata->rolePerActor, pdata->k, pdata->n);
    printf("\nprintf scene per role: \n");
    printMatrix(pdata->scenePerRole, pdata->n, pdata->s);

    firstCastDivas(pdata,cdata);

    printf("\ndivas initial: \n");
    printMatrix(cdata->castMatrix, cdata->k, cdata->s);

    castDivas(pdata,cdata);

    printf("\ndivas done: \n");
    printMatrix(cdata->castMatrix, cdata->k, cdata->s);

    castActors(pdata, cdata);

    printf("\n casting done: \n");
    printMatrix(cdata->castMatrix, cdata->k, cdata->s);
    printArray(cdata->roleCasted, pdata->n);

    destroyCDATA(cdata);
    destroyPDATA(pdata);
    return 0;
}
