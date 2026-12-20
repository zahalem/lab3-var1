#include <stdio.h>
#include <stdlib.h>
#include "operations.h"

int queue_push(Queue *q, double n){
    QueueNode *qn = (QueueNode *)malloc(sizeof(QueueNode));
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


int queue_take_front(Queue *q, double *num){
    if (q->head == NULL){
        return 0;
    }

    QueueNode *first = q->head;
    q->head = first->link;
    if (q->head == NULL){
        q->tail = NULL;
    }

    if (num != NULL){
        *num = first->num;
    }
    free(first);
    return 1;
}


QueueNode *queue_at(Queue *q, int index){
    if (index < 0 || q->head == NULL){
        return NULL;
    }

    QueueNode *last = q->tail;
    QueueNode *found = NULL;
    int i = 0;
    while (q->head != NULL){
        int finished = q->head == last;
        if (!queue_push(q, q->head->num)){
            return NULL;
        }
        queue_take_front(q, NULL);
        if (i == index){
            found = q->tail;
        }
        if (finished){
            break;
        }
        i++;
    }
    return found;
}


char *Queue_to_str(Queue *q){
    char *str = (char *)malloc(sizeof(char));
    if (str == NULL){
        return NULL;
    }

    int ok = 1;
    str[0] = '\0';
    int len = 0;
    char *tmp;
    Queue q2 = {0};
    double num;

    while (queue_take_front(q, &num)){
        if (!queue_push(&q2, num)){
            while (queue_take_front(&q2, NULL)){
            }
            free(str);
            return NULL;
        }

        if (ok){
            int strlen = snprintf(NULL, 0, "%.8g ", num);
            if (strlen < 0){
                ok = 0;
            } else {
                tmp = (char *)realloc(str, len + strlen + 1);
                if (tmp == NULL){
                    ok = 0;
                } else {
                    str = tmp;
                    int mist = snprintf(str + len, strlen + 1, "%.8g ", num);
                    if (mist < 0){
                        ok = 0;
                    } else {
                        len = len + strlen;
                    }
                }
            }
        }
    }

    while (queue_take_front(&q2, &num)){
        if (!queue_push(q, num)){
            while (queue_take_front(&q2, NULL)){
            }
            free(str);
            return NULL;
        }
    }

    if (ok == 0){
        free(str);
        return NULL;
    }
    return str;
}
