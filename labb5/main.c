#include <stdio.h>

#include "struct.h"

PDATA* readProblem(){
    int n, s, k;
    scanf("%d%d%d", &n, &s, &k);

    PDATA* pdata = initPDATA(n, s, k);
}



int main(){
    PDATA* pdata = readProblem();

    return 0;
}
