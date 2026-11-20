#include <stdio.h>
#include <stdlib.h>
#include "operations.h"
#define MAX_LEN 1024

int main(void){
    printf("Введите числа через пробел: ");
    char str[MAX_LEN];
    if (fgets(str, MAX_LEN, stdin) == NULL){
        printf("\nВвод закрыт (конец файла). Программа завершает работу.\n");
        exit(0);
    }
    printf("%s", str);

    Queue q = {0};
    if (!parse_row(str, &q)){
        printf("Ошибка в введенной вами строке(Пример правильной: 1 2 3)");
        return 0;
    };
    QueueNode *curr = q.head;
    while (curr != NULL){
        printf("%.8g ", curr->num);
        curr = curr->link;
    }
    queue_clear(&q);
    return 0;
}