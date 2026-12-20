#include <stdio.h>
#include <time.h>
#include "operations.h"
#include "sort.h"
#include "timing.h"

int time_sorts(Queue *q, Queue *q2, double *res1, double *res2){
    clock_t startt = clock();
    int sorted1 = queue_selection_sort(q);
    clock_t endt = clock();
    *res1 = (double)(endt - startt) / CLOCKS_PER_SEC;

    startt = clock();
    int sorted2 = fast_sort(q2);
    endt = clock();
    *res2 = (double)(endt - startt) / CLOCKS_PER_SEC;

    return sorted1 && sorted2;
}


int file_creator(char *path, FILE *timings){
    FILE *f = fopen(path, "r");
    int count = 0;
    Queue q = {0};
    Queue q2 = {0};
    if (f == NULL){
        printf("Не удалось открыть файл %s.\n", path);
        while (queue_take_front(&q, NULL)){
        }
        while (queue_take_front(&q2, NULL)){
        }
        return 0;
    }
    double number;
    while (fscanf(f, "%lf", &number) == 1){
        count += 1;
        if (queue_push(&q, number) == 0){
            fclose(f);
            while (queue_take_front(&q, NULL)){
            }
            while (queue_take_front(&q2, NULL)){
            }
            return 0;
        }
        if (queue_push(&q2, number) == 0){
            fclose(f);
            while (queue_take_front(&q, NULL)){
            }
            while (queue_take_front(&q2, NULL)){
            }
            return 0;
        }
    }
    clock_t startt = clock();
    int sorted = queue_selection_sort(&q);
    clock_t endt = clock();
    double res1 = (double)(endt - startt) / CLOCKS_PER_SEC;

    startt = clock();
    if (sorted){
        sorted = fast_sort(&q2);
    }
    endt = clock();
    double res2 = (double)(endt - startt) / CLOCKS_PER_SEC;

    if (sorted && (count <= 30 || res1 == 0 || res2 == 0)){
        int repeat = 1000;
        int batches = 1;
        if (count <= 30){
            batches = 48;
        }
        res1 = 0;
        res2 = 0;

        for (int batch = 0; sorted && batch < batches; batch++){
            Queue arr1[1000] = {0};
            Queue arr2[1000] = {0};

            rewind(f);
            while (sorted && fscanf(f, "%lf", &number) == 1){
                for (int i = 0; sorted && i < repeat; i++){
                    sorted = queue_push(&arr1[i], number) && queue_push(&arr2[i], number);
                }
            }

            for (int pass = 0; sorted && pass < 2; pass++){
                startt = clock();
                if ((batch + pass) % 2 == 0){
                    for (int i = 0; sorted && i < repeat; i++){
                        sorted = queue_selection_sort(&arr1[i]);
                    }
                    endt = clock();
                    res1 += (double)(endt - startt) / CLOCKS_PER_SEC;
                } else {
                    for (int i = 0; sorted && i < repeat; i++){
                        sorted = fast_sort(&arr2[i]);
                    }
                    endt = clock();
                    res2 += (double)(endt - startt) / CLOCKS_PER_SEC;
                }
            }

            for (int i = 0; i < repeat; i++){
                while (queue_take_front(&arr1[i], NULL)){
                }
                while (queue_take_front(&arr2[i], NULL)){
                }
            }
        }
        res1 = res1 / repeat / batches;
        res2 = res2 / repeat / batches;
    }
    if (sorted){
        sorted = fprintf(timings, "%d,%.17f,%.17f\n", count, res1, res2) >= 0;
    }

    if (fclose(f) != 0){
        printf("Ошибка при закрытии файла.");
        while (queue_take_front(&q, NULL)){
        }
        while (queue_take_front(&q2, NULL)){
        }
        return 0;
    }
    while (queue_take_front(&q, NULL)){
    }
    while (queue_take_front(&q2, NULL)){
    }
    return sorted;
}
