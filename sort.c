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

QueueNode *middl_el_finder(QueueNode *l, QueueNode *r){
    QueueNode *currleft = l;
    QueueNode *currright = r;
    while (currleft != currright && currleft != currright->prev){
        currleft = currleft->link;
        currright = currright->prev;
    }
    return currleft;
}

QueueNode* hoare_partition(QueueNode *left, QueueNode *right ){
    QueueNode *mid = middl_el_finder(left, right);
    double pivot = mid->num;
    while (1){
        while (left->num < pivot){
            left = left->link;
        }
        while (right->num > pivot){
            right = right->prev;
        }
        if (left == right || right->link == left){
            return right;
        } else {
            double tmp = 0;
            tmp = left->num;
            left->num = right->num;
            right->num = tmp;
            left = left->link;
            right = right->prev;
        }
    }
}


void fast_sort(QueueNode *l, QueueNode *r){
    if (l == NULL || r == NULL || l == r){
        return;
    }
    QueueNode *split = hoare_partition(l , r);
    fast_sort(l, split);
    fast_sort(split->link, r);
}