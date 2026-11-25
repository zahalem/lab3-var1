#include <stdio.h>
#include <stdlib.h>
#include "operations.h"
#include "sort.h"
#define MAX_LEN 1024

int main(void){
    printf("Введите числа через пробел: ");
    char str[MAX_LEN];
    if (fgets(str, MAX_LEN, stdin) == NULL){
        printf("\nВвод закрыт (конец файла). Программа завершает работу.\n");
        exit(0);
    }

    Queue q = {0};
    if (!parse_row(str, &q)){
        printf("Ошибка в введенной вами строке(Пример правильной: 1 2 3)");
        return 0;
    };


    FILE *f = fopen("result.txt", "w") ;
    if (f == NULL){
        printf("Ошибка открытия файла.");
        queue_clear(&q);
        return 1;
    }
    int pu = fputs(str, f);
    if (fclose(f) == EOF){
        printf("Ошибка при закрытии файла.");
        queue_clear(&q);
        return 1;
    }
    if (pu == EOF){
        printf("Ошибка при заполнении файла.");
        queue_clear(&q);
        return 1;
    }

    queue_selection_sort(&q);

    f = fopen("result.txt", "a") ;
    if (f == NULL){
        printf("Ошибка открытия файла.");
        queue_clear(&q);
        return 1;
    }
    QueueNode *curr = q.head;
    while (curr != NULL){
        fprintf(f, "%.8g ", curr->num);
        curr = curr->link;
    }
    
    if (fclose(f) == EOF){
        printf("Ошибка при закрытии файла.");
        queue_clear(&q);
        return 1;
    }
    if (pu == EOF){
        printf("Ошибка при заполнении файла.");
        queue_clear(&q);
        return 1;
    }

    queue_clear(&q);
    return 0;
}