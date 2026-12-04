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
    if (q->tail == NULL){
        q->head = qn;
        
    } else {
        q->tail->link = qn;
    }
    q->tail = qn;
    return 1;
}


void queue_clear(Queue *q){
    QueueNode *cur = queue_take_front(q);
    while (cur != NULL){
        free(cur);
        cur = queue_take_front(q);
    }
}



QueueNode *queue_take_front(Queue *q){
    if (q->head == NULL){
        return NULL;
    }
    QueueNode *first = q->head;
    q->head = q->head->link;
    if (q->head == NULL){
        q->tail = NULL;
    }
    first->link = NULL;
    return first;
}


void queue_append_node(Queue *q, QueueNode *el){
    if (el == NULL){
        return;
    }
    if (q->head == NULL){
        q->head = el;
    } else {
        q->tail->link = el;
    }
    q->tail = el;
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



QueueNode *queue_at(Queue *q, int index){
    Queue tmp = {0};
    QueueNode* mem = NULL;
    int i = 0;
    QueueNode* cur = queue_take_front(q);
    while (cur != NULL){
        if (i == index){
            mem = cur;
        }
        queue_append_node(&tmp, cur);
        cur = queue_take_front(q);
        i += 1;
    }
    cur = queue_take_front(&tmp);
    while (cur != NULL){
        queue_append_node(q, cur);
        cur = queue_take_front(&tmp);
    }
    return mem;
}


int queue_count(Queue *q){
    Queue tmp = {0};
    int count = 0;
    QueueNode* cur = queue_take_front(q);
    while (cur != NULL){
        queue_append_node(&tmp, cur);
        cur = queue_take_front(q);
        count += 1;
    }
    cur = queue_take_front(&tmp);
    while (cur != NULL){
        queue_append_node(q, cur);
        cur = queue_take_front(&tmp);
    }
    return count;
}


int queue_edit(Queue *q, int index, double newnum){
    QueueNode *elforswap = queue_at(q, index);
    if (elforswap == NULL){
        return 0;
    }
    elforswap->num =  newnum;
    return 1;
}