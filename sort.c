#include <stdio.h>
#include <stdlib.h>
#include "operations.h"
#include "sort.h"
void queue_selection_sort(Queue *q){
    Queue sorted = {0};
    while (1){
        QueueNode* el = queue_take_front(q);
        if (el == NULL){
            break;
        }
        Queue rest = {0};
        QueueNode* el2 = queue_take_front(q);
        while (el2 != NULL){
            if (el2->num < el->num){
                queue_append_node(&rest, el);
                el = el2;
            } else {
                queue_append_node(&rest, el2);
            }
            el2 = queue_take_front(q);
        }
        queue_append_node(&sorted, el);
        QueueNode* retel = queue_take_front(&rest);
        while (retel != NULL){
            queue_append_node(q, retel);
            retel = queue_take_front(&rest);
        }
    }
    QueueNode* retel = queue_take_front(&sorted);
        while (retel != NULL){
            queue_append_node(q, retel);
            retel = queue_take_front(&sorted);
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