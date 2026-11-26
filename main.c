#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include "operations.h"
#include "sort.h"
#define MAX_LEN 1024

int main(int argc, char ** argv){
    FILE *f;
    if (argc == 3 && strcmp(argv[1], "--file") == 0){
        printf("Предыдущие ряды: \n");
        f = fopen(argv[2], "r");
        if (f == NULL){
            printf("Ошибка открытия файла.");
            return 1;
        }
        int c = fgetc(f);
        while (c != EOF){
            printf("%c", c);
            c = fgetc(f);
        }
        fclose(f);
        printf("\n");
        return 0;
    }
    Queue q = {0};
    Queue q2 = {0};

    if (argc == 2 && strcmp(argv[1], "diff") == 0){
        f = fopen("test-70000.txt", "r");
        if (f == NULL){
            printf("Не удалось открыть файл test-70000.txt.");
            queue_clear(&q);
            queue_clear(&q2);
            return 1;
        }
        double number;
        while (fscanf(f, "%lf", &number) == 1){
            if (queue_push(&q, number) == 0){
                fclose(f);
                queue_clear(&q);
                queue_clear(&q2);
                return 1;
            }
            if (queue_push(&q2, number) == 0){
                fclose(f);
                queue_clear(&q);
                queue_clear(&q2);
                return 1;
            }
        }
        fclose(f);
        clock_t startt = clock();
        queue_selection_sort(&q);
        clock_t endt = clock();
        double res1 = (double)(endt - startt) / CLOCKS_PER_SEC;

        startt = clock();
        fast_sort(q2.head, q2.tail);
        endt = clock();
        double res2 = (double)(endt - startt) / CLOCKS_PER_SEC;
        printf("Скорость сортировки прямого выбора: %.6f. Скорость сортировки Хаора: %.6f. \n", res1, res2);
        queue_clear(&q);
        queue_clear(&q2);
        return 0;
    }
    while (1){
        printf("Введите числа через пробел: ");
        char str[MAX_LEN];
        if (fgets(str, MAX_LEN, stdin) == NULL){
            printf("\nВвод закрыт (конец файла). Программа завершает работу.\n");
            exit(0);
        }


        if (!parse_row(str, &q)){
            printf("Ошибка в введенной вами строке(Пример правильной: 1 2 3)");
            return 1;
        }
        if (!parse_row(str, &q2)){
            printf("Ошибка в введенной вами строке(Пример правильной: 1 2 3)");
            queue_clear(&q);
            return 1;
        }

        FILE *f = fopen("result.txt", "w") ;
        if (f == NULL){
            printf("Ошибка открытия файла.");
            queue_clear(&q);
            queue_clear(&q2);
            return 1;
        }
        int pu = fputs(str, f);
        if (fclose(f) == EOF){
            printf("Ошибка при закрытии файла.");
            queue_clear(&q);
            queue_clear(&q2);
            return 1;
        }
        if (pu == EOF){
            printf("Ошибка при заполнении файла.");
            queue_clear(&q);
            queue_clear(&q2);
            return 1;
        }


        clock_t startt = clock();
        queue_selection_sort(&q);
        clock_t endt = clock();
        double res1 = (double)(endt - startt) / CLOCKS_PER_SEC;

        startt = clock();
        fast_sort(q2.head, q2.tail);
        endt = clock();
        double res2 = (double)(endt - startt) / CLOCKS_PER_SEC;
        printf("Отсортированный: \n");
        QueueNode *curr = q2.head;
        while (curr != NULL){
            printf("%.8g ", curr->num);
            curr = curr->link;
        }
        printf("\n");
        f = fopen("result.txt", "a") ;
        if (f == NULL){
            printf("Ошибка открытия файла.");
            queue_clear(&q);
            queue_clear(&q2);
            return 1;
        }
        curr = q.head;
        while (curr != NULL){
            fprintf(f, "%.8g ", curr->num);
            curr = curr->link;
        }

        if (fclose(f) == EOF){
            printf("Ошибка при закрытии файла.");
            queue_clear(&q);
            queue_clear(&q2);
            return 1;
        }
        printf("Скорость сортировки прямого выбора: %.6f. Скорость сортировки Хаора: %.6f. \n", res1, res2);





        queue_clear(&q);
        queue_clear(&q2);
        printf("Введите 1 для завершения. Любой другой символ для продолжения: ");
        if (fgets(str, MAX_LEN, stdin) == NULL){
            printf("Ошибка при считывании. Программа завершена.");
            return 1;
        }
        if (strcmp(str, "1\n") == 0){
            printf("Прогрмма завершена.");

            return 0;
        }
    }
}