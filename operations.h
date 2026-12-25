typedef struct QueueNode {
    double num;
    struct QueueNode *link;
} QueueNode;

typedef struct Queue{
    QueueNode *head;
    QueueNode *tail;
} Queue;

int queue_push(Queue *, double n);
int queue_take_front(Queue *q, double *num);
QueueNode *queue_at(Queue *q, int);
char *Queue_to_str(Queue *);
