#include <stdio.h>
#include <stdlib.h>
#include "operations.h"
#include "sort.h"
    void queue_selection_sort(Queue *q){
        Queue sorted = {0};
        QueueNode *curmin = take_min_el(q);
        while(curmin != NULL){
            queue_append_node(&sorted, curmin);
            curmin = take_min_el(q);
        }
        Queue_copy(&sorted, q);   
    }



int queue_partition(Queue* q, Queue* less, Queue *equal, Queue *greather){
    QueueNode *piv = queue_take_front(q);
    if (piv == NULL){
        return 0;
    }
    double pivot = piv->num;
    queue_append_node(equal, piv);
    QueueNode *cur = queue_take_front(q);
    while (cur != NULL){
        if(cur->num < pivot){
            queue_append_node(less, cur);
        } else if (cur->num == pivot){
            queue_append_node(equal, cur);
        } else {
            queue_append_node(greather, cur);
        }
        cur = queue_take_front(q);
    }
    return 1;
}


void fast_sort(Queue *q){
    
    Queue less = {0};
    Queue equal = {0};
    Queue greather = {0};
    if (queue_partition(q, &less, &equal, &greather) == 0){
        return;
    }
    fast_sort(&less);
    fast_sort(&greather);
    QueueNode *cur = queue_take_front(&less);
    while (cur != NULL){
        queue_append_node(q, cur);
        cur = queue_take_front(&less);
    }
    cur = queue_take_front(&equal);
    while (cur != NULL){
        queue_append_node(q, cur);
        cur = queue_take_front(&equal);
    }
    cur = queue_take_front(&greather);
    while (cur != NULL){
        queue_append_node(q, cur);
        cur = queue_take_front(&greather);
    }
}