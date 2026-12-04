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



void queue_partition(Queue* q, Queue* less, Queue *equal, Queue *greather){
    int qcount = queue_count(q);
    if (qcount == 0){
        return;
    } 
    double pivot = queue_at(q, (qcount - 1) / 2)->num;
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
}


void fast_sort(Queue *q){
    if (queue_count(q) < 2){
        return;
    }
    Queue less = {0};
    Queue equal = {0};
    Queue greather = {0};
    queue_partition(q, &less, &equal, &greather);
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