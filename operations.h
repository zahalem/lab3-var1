typedef struct QueueNode {
    double num;
    struct QueueNode *link;
} QueueNode;

typedef struct Queue{
    QueueNode *head;
    QueueNode *tail;
} Queue;

int queue_push(Queue *q, double n);
int queue_take_front(Queue *q, double *num);
QueueNode *queue_at(Queue *q, int index);//dont use< but leave
char *Queue_to_str(Queue *q);//mb
