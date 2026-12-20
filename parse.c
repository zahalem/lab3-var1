#include <stdlib.h>
#include "operations.h"
#include "parse.h"

int parse_row(char *s, Queue *q){
    char *end;
    char *start = s;
    while (1){
        double f = strtod(start, &end);
        if (end == start){
            break;
        }
        if (!queue_push(q, f)){
            while (queue_take_front(q, NULL)){
            }
            return 0;
        }
        start = end;
    }
    if (q->head == NULL){
        return 0;
    }
    return 1;
}
