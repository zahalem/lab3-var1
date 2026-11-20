#include <stdio.h>
#include <stdlib.h>
double *parse_row(char *s,int *count){
    char *end;
    char *start = s;
    double *res = NULL;
    int lenv = 0;
    while (1){
        double *tmp = NULL;
        double f = strtod(start, &end); 
        if (end == start){
            break;
        } 
        tmp = realloc(res, (lenv + 1) * sizeof(*res));
        if (tmp == NULL){
            free(res);
            return NULL;
        }
        res = tmp;
        res[lenv] = f;
        lenv = lenv + 1;
        *count = lenv;
        start = end;
    }
    return res;
}
