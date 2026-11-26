#include <stdio.h>
#include <stdlib.h>
#include "operations.h"

int queue_push(Queue *q, double n){
    QueueNode *qn = malloc(sizeof(QueueNode));
    if (qn == NULL){
        return 0;
    }
    qn->num = n;
    qn->link = NULL;
    qn->prev = q->tail;
    if (q->tail == NULL){
        q->head = qn;
        
    } else {
        q->tail->link = qn;
    }
    q->tail = qn;
    return 1;
}


void queue_clear(Queue *q){
    QueueNode *cur = q->head;
    while (1){
        if (cur == NULL){
            break;
        }
        QueueNode *next = cur->link;
        free(cur);
        cur = next;
    }
    q->head = NULL;
    q->tail = NULL;
}


int parse_row(char *s, Queue *q){
    char *end;
    char *start = s;
    while (1){
        double f = strtod(start, &end); 
        if (end == start){
            break;
        } 
        if (!queue_push(q, f)){
            queue_clear(q);
            return 0;
        }
        start = end;
    }
    if (q->head == NULL){
        return 0;
    }
    return 1;
}