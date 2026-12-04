#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include "operations.h"
#include "sort.h"
#define MAX_LEN 1024

int queue_print(Queue *q, FILE *out);
int file_creator(char *path, FILE *timings);

int main(int argc, char ** argv){
    FILE *f;
    if (argc == 2 && strcmp(argv[1], "show") == 0){
        f = fopen("timings.csv", "w");
        if (f == NULL){
            printf("Ошибка открытия файла.");
            return 1;
        }
        fprintf(f, "n,selection_sec,hoare_sec\n");
        file_creator("test-data/test-05000.txt",f);
        file_creator("test-data/test-06000.txt",f);
        file_creator("test-data/test-07000.txt",f);
        file_creator("test-data/test-08000.txt",f);
        file_creator("test-data/test-09000.txt",f);
        file_creator("test-data/test-10000.txt",f);
        file_creator("test-data/test-12000.txt",f);
        file_creator("test-data/test-14000.txt",f);
        file_creator("test-data/test-16000.txt",f);
        file_creator("test-data/test-18000.txt",f);
        file_creator("test-data/test-20000.txt",f);
        file_creator("test-data/test-22000.txt",f);
        file_creator("test-data/test-24000.txt",f);
        file_creator("test-data/test-26000.txt",f);
        file_creator("test-data/test-28000.txt",f);
        file_creator("test-data/test-30000.txt",f);
        file_creator("test-data/test-32000.txt",f);
        file_creator("test-data/test-34000.txt",f);
        file_creator("test-data/test-36000.txt",f);
        file_creator("test-data/test-38000.txt",f);
        file_creator("test-data/test-40000.txt",f);
        file_creator("test-data/test-42000.txt",f);
        file_creator("test-data/test-44000.txt",f);
        file_creator("test-data/test-46000.txt",f);
        file_creator("test-data/test-48000.txt",f);
        file_creator("test-data/test-50000.txt",f);
        file_creator("test-data/test-55000.txt",f);
        file_creator("test-data/test-60000.txt",f);
        file_creator("test-data/test-65000.txt",f);
        file_creator("test-data/test-70000.txt",f);
        fclose(f);
        system(".\\.venv\\Scripts\\python.exe show.py");
        return 0;
    }

    for (int i = 1; i < argc; i++){
        if (argc > i + 1 && strcmp(argv[i], "--file") == 0 && strcmp(argv[i + 1], "result.txt") == 0){
            printf("Предыдущие ряды: \n");
            f = fopen(argv[i + 1], "r");
            if (f == NULL){
                printf("Ошибка открытия файла.");
                return 1;
            }
            int c = fgetc(f);
            while (c != EOF){
                printf("%c", c);
                c = fgetc(f);
            }
            if (fclose(f) != 0){
                printf("Не удалось закрыть файл.");
                return 1;
            }
            printf("\n");
            return 0;
        }
    }    
    Queue q = {0};
    Queue q2 = {0};
    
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
        if (fclose(f) != 0){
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
        fast_sort(&q2);
        endt = clock();
        double res2 = (double)(endt - startt) / CLOCKS_PER_SEC;
        printf("Отсортированный: \n");
        queue_print(&q2, stdout);
        printf("\n");
        f = fopen("result.txt", "a") ;
        if (f == NULL){
            printf("Ошибка открытия файла.");
            queue_clear(&q);
            queue_clear(&q2);
            return 1;
        }
        queue_print(&q, f);
        if (fclose(f) != 0){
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


int queue_print(Queue *q, FILE *out){
    Queue tmp = {0};
    int f = 1;
    QueueNode *cur = queue_take_front(q);
    while (cur != NULL){
        if (fprintf(out,"%.08g ", cur->num) < 0){
            f = 0;
        };
        queue_append_node(&tmp, cur);
        cur = queue_take_front(q);
    }
    cur = queue_take_front(&tmp);
    while (cur != NULL){
        queue_append_node(q, cur);
        cur = queue_take_front(&tmp);
    }
    if (f == 0){
        return 0;
    }
    return 1;
}


int file_creator(char *path, FILE *timings){
    FILE *f = fopen(path, "r");
    int count = 0;
    Queue q = {0};
    Queue q2 = {0};
    if (f == NULL){
        printf("Не удалось открыть файл test-70000.txt.");
        queue_clear(&q);
        queue_clear(&q2);
        return 0;
    }
    double number;
    while (fscanf(f, "%lf", &number) == 1){
        count += 1;
        if (queue_push(&q, number) == 0){
            fclose(f);
            queue_clear(&q);
            queue_clear(&q2);
            return 0;
        }
        if (queue_push(&q2, number) == 0){
            fclose(f);
            queue_clear(&q);
            queue_clear(&q2);
            return 0;
        }
    }
    clock_t startt = clock();
    queue_selection_sort(&q);
    clock_t endt = clock();
    double res1 = (double)(endt - startt) / CLOCKS_PER_SEC;

    startt = clock();
    fast_sort(&q2);
    endt = clock();
    double res2 = (double)(endt - startt) / CLOCKS_PER_SEC;

    fprintf(timings, "%d,%.6f,%.06f\n",count, res1, res2);

    if (fclose(f) == EOF){
        printf("Ошибка при закрытии файла.");
        queue_clear(&q);
        queue_clear(&q2);
        return 0;
    }
    queue_clear(&q);
    queue_clear(&q2);
    return 1;
}