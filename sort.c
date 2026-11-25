#include <stdio.h>
#include <stdlib.h>
#include "operations.h"
#include "sort.h"
void queue_selection_sort(Queue *q){
    QueueNode *currstart = q->head;
    if (currstart == NULL){
        return;
    }
    while (1){
        QueueNode *curr = currstart->link;
        QueueNode *currswaplink = currstart;
        if (curr == NULL){
            return;
        }
        double minnum = currstart->num;
        while (curr != NULL){
            if (curr->num < minnum){
                minnum = curr->num;
                currswaplink = curr;
            }
            curr = curr->link;
        }
        double tmp = 0;
        tmp = currstart->num;
        currstart->num = currswaplink->num;
        currswaplink->num = tmp;


        currstart = currstart->link;
    }
    
}