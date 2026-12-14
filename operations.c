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
    QueueNode *memlink = q->tail;
    QueueNode* mem = NULL;
    int i = 0;
    QueueNode* cur = queue_take_front(q);
    while (cur != NULL){
        if (i == index){
            mem = cur;
        }
        queue_append_node(q, cur);
        if (cur == memlink){
            break;
        }
        cur = queue_take_front(q);
        i += 1;
    }
    return mem;
}


int queue_edit(Queue *q, int index, double newnum){
    QueueNode *elforswap = queue_at(q, index);
    if (elforswap == NULL){
        return 0;
    }
    elforswap->num =  newnum;
    return 1;
}


QueueNode *take_min_el(Queue *q){
    QueueNode *min = queue_take_front(q);
    if (min == NULL){
        return NULL;
    }

    QueueNode* linkmem = q->tail;
    QueueNode *cur = queue_take_front(q);
    while(cur != NULL){
        if (cur->num < min->num){
            queue_append_node(q, min);
            min = cur;
        } else {
            queue_append_node(q, cur);
        }
        if (cur == linkmem){
            break;
        }
        cur = queue_take_front(q);
    }
    return min;
}



void Queue_copy(Queue *what, Queue *where){
    where->head = what->head;
    where->tail = what->tail;
    what->head = NULL;
    what->tail = NULL;
}


char *Queue_to_str(Queue *q){
    char *str = malloc(sizeof(char));
    int ok = 1;
    if (str == NULL){
        return NULL;
    }
    str[0] = '\0';
    int len = 0;
    char *tmp;
    QueueNode *mem = q->tail;
    QueueNode *cur = queue_take_front(q);
    while (cur != NULL){
        if (ok){
            int strlen = snprintf(NULL, 0, "%.8g ", cur->num);
            if (strlen < 0){
                ok = 0;
            } else {
                tmp = realloc(str, len + strlen + 1);
                if (tmp == NULL){
                    ok = 0;
                } else {
                    str = tmp;
                    int mist = snprintf(str + len, strlen + 1, "%.8g ", cur->num);
                    if (mist < 0){
                        ok = 0;
                    } else {
                        len = len + strlen;
                        }
                    }
                }
            }
        queue_append_node(q, cur);
        if (cur == mem){
            break;
        }
        cur = queue_take_front(q);
    }
    if (ok == 0){
        free(str);
        return NULL;
    }
    return str;
}