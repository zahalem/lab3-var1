typedef struct QueueNode {
    double num;
    struct QueueNode *link;
    struct QueueNode *prev;   
} QueueNode;

typedef struct Queue{
    QueueNode *head;
    QueueNode *tail;
} Queue;

int queue_push(Queue *q, double n);
void queue_clear(Queue *q);
int parse_row(char *s, Queue *q);