typedef struct QueueNode {
    double num;
    struct QueueNode *link;
    struct QueueNode *prev;   // убрать прев;
} QueueNode;

typedef struct Queue{
    QueueNode *head;
    QueueNode *tail;
} Queue;

int queue_push(Queue *q, double n);
void queue_clear(Queue *q);
QueueNode *queue_take_front(Queue *q);
void queue_append_node(Queue *q, QueueNode *el);
int parse_row(char *s, Queue *q);
QueueNode *queue_at(Queue *q, int index);