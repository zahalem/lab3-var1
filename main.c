#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "operations.h"
#include "parse.h"
#include "timing.h"

int queue_print(char *str, FILE *out);

int main(int argc, char *argv[]){
    FILE *f;
    int known_mode = 0;
    if (argc == 2 && strcmp(argv[1], "show") == 0){
        known_mode = 1;
        f = fopen("timings.csv", "w");
        if (f == NULL){
            printf("Не удалось открыть timings.csv.\n");
        } else {
            fprintf(f, "n,selection_sec,hoare_sec\n");
            file_creator("test-data/test-00013.txt", f);
            file_creator("test-data/test-00015.txt", f);
            file_creator("test-data/test-00017.txt", f);
            file_creator("test-data/test-00018.txt", f);
            file_creator("test-data/test-00019.txt", f);
            file_creator("test-data/test-00020.txt", f);
            file_creator("test-data/test-00022.txt", f);
            file_creator("test-data/test-00024.txt", f);
            file_creator("test-data/test-00026.txt", f);
            file_creator("test-data/test-00028.txt", f);
            file_creator("test-data/test-00030.txt", f);
            file_creator("test-data/test-00035.txt", f);
            file_creator("test-data/test-00040.txt", f);
            file_creator("test-data/test-00050.txt",f);
            file_creator("test-data/test-00075.txt",f);
            file_creator("test-data/test-00100.txt",f);
            file_creator("test-data/test-00150.txt",f);
            file_creator("test-data/test-00200.txt",f);
            file_creator("test-data/test-00500.txt",f);
            file_creator("test-data/test-01000.txt",f);
            file_creator("test-data/test-02000.txt",f);
            file_creator("test-data/test-03000.txt",f);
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
            file_creator("test-data/test-60000.txt",f);
            file_creator("test-data/test-65000.txt",f);
            file_creator("test-data/test-70000.txt",f);
            if (fclose(f) != 0){
                printf("Не удалось закрыть timings.csv.\n");
            } else if (system(".\\.venv\\Scripts\\python.exe show.py") != 0){
                printf("Не удалось построить графики.\n");
            } else {
                return 0;
            }
        }
    }

    for (int i = 1; !known_mode && i < argc; i++){
        if (strcmp(argv[i], "--file") != 0){
            continue;
        }
        known_mode = 1;
        if (i + 1 >= argc){
            printf("После --file укажи имя файла.\n");
            break;
        }

        f = fopen(argv[i + 1], "r");
        if (f == NULL){
            printf("Ошибка открытия файла.\n");
            break;
        }

        printf("Предыдущие ряды:\n");
        int c = fgetc(f);
        while (c != EOF){
            printf("%c", c);
            c = fgetc(f);
        }

        int read_error = ferror(f);
        if (fclose(f) != 0){
            printf("\nНе удалось закрыть файл.\n");
            break;
        }
        if (read_error){
            printf("\nОшибка чтения файла.\n");
            break;
        }

        printf("\n");
        return 0;
    }
    if (argc > 1 && !known_mode){
        printf("Неизвестный аргумент.\n");
        return 1;
    }

    Queue q = {0};
    Queue q2 = {0};
    
    while (1){
        printf("Введите числа через пробел: ");
        char str[1024];
        if (fgets(str, 1024, stdin) == NULL){
            printf("\nНе удалось считать строку.\n");
            return 1;
        }


        if (!parse_row(str, &q)){
            printf("Ошибка в введенной вами строке(Пример правильной: 1 2 3)\n");
            continue;
        }
        if (!parse_row(str, &q2)){
            printf("Ошибка в введенной вами строке(Пример правильной: 1 2 3\n");
            while (queue_take_front(&q, NULL)){
            }
            continue;
        }

        double res1;
        double res2;
        if (time_sorts(&q, &q2, &res1, &res2)){
            char *qinstr = Queue_to_str(&q2);
            if (qinstr == NULL){
                printf("Не удалось подготовить ряд к выводу.\n");
            } else {
                printf("Отсортированный: ");
                if (!queue_print(qinstr, stdout)){
                    printf("Не удалось вывести результат.");
                }
                printf("\n");

                FILE *f = fopen("result.txt", "w");
                if (f == NULL){
                    printf("Ошибка открытия файла.\n");
                } else {
                    if (fputs(str, f) == EOF || fputs(qinstr, f) == EOF){
                        printf("Ошибка записи в файл.\n");
                    }
                    if (fclose(f) != 0){
                        printf("Ошибка при закрытии файла.\n");
                    }
                }
                free(qinstr);
            }
            printf("Скорость сортировки прямого выбора: %.6f. Скорость сортировки Хаора: %.6f. \n", res1, res2);
        } else {
            printf("Не удалось отсортировать ряд.\n");
        }

        while (queue_take_front(&q, NULL)){
        }
        while (queue_take_front(&q2, NULL)){
        }
        if (argc > 1){
            return 0;
        }

        while (1){
            printf("Повторить? (y/n): ");
            if (fgets(str, 1024, stdin) == NULL){
                printf("Ошибка при считывании.\n");
                return 1;
            }
            if (strcmp(str, "n\n") == 0){
                return 0;
            }
            if (strcmp(str, "y\n") == 0){
                break;
            }
        }
    }
}


int queue_print(char *str, FILE *out){
    int f = 1;
    if (fprintf(out,"%s", str) < 0){
        f = 0;
    }
    if (f == 0){
        return 0;
    }
    return 1;
}
