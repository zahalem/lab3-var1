#include <stdio.h>
#include <stdlib.h>
#include "operations.h"
#include "sort.h"
int queue_selection_sort(Queue *q){
    Queue tmp = {0};
    Queue sorted = {0};
    double min;
    double num;
    int ok = 1;

    while (ok && queue_take_front(q, &min)){
        while (ok && queue_take_front(q, &num)){
            if (num < min){
                ok = queue_push(&tmp, min);
                min = num;
            } else {
                ok = queue_push(&tmp, num);
            }
        }

        if (ok){
            ok = queue_push(&sorted, min);
        }

        while (ok && queue_take_front(&tmp, &num)){
            ok = queue_push(q, num);
        }
    }

    while (ok && queue_take_front(&sorted, &num)){
        ok = queue_push(q, num);
    }

    while (queue_take_front(&tmp, NULL)){
    }
    while (queue_take_front(&sorted, NULL)){
    }

    return ok;
}


int queue_partition(Queue *q, Queue *less, Queue *equal, Queue *greather){
    double pivot;
    if (!queue_take_front(q, &pivot)){
        return 1;
    }

    int ok = queue_push(equal, pivot);
    double num;
    while (ok && queue_take_front(q, &num)){
        if (num < pivot){
            ok = queue_push(less, num);
        } else if (num > pivot){
            ok = queue_push(greather, num);
        } else {
            ok = queue_push(equal, num);
        }
    }
    return ok;
}


int fast_sort(Queue *q){
    if (q->head == q->tail){
        return 1;
    }

    Queue less = {0};
    Queue equal = {0};
    Queue greather = {0};
    int ok = queue_partition(q, &less, &equal, &greather);
    if (ok){
        ok = fast_sort(&less) && fast_sort(&greather);
    }

    double num;
    while (ok && queue_take_front(&less, &num)){
        ok = queue_push(q, num);
    }
    while (ok && queue_take_front(&equal, &num)){
        ok = queue_push(q, num);
    }
    while (ok && queue_take_front(&greather, &num)){
        ok = queue_push(q, num);
    }

    while (queue_take_front(&less, NULL)){
    }
    while (queue_take_front(&equal, NULL)){
    }
    while (queue_take_front(&greather, NULL)){
    }
    return ok;
}
