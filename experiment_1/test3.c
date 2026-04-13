#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

// 定义栈
typedef struct {
    int data[MAX_SIZE];
    int top;
} Stack;

void initStack(Stack *s) { s->top = -1; }
void push(Stack *s, int val) { s->data[++(s->top)] = val; }
int pop(Stack *s) { return s->data[(s->top)--]; }
int peek(Stack *s) { return s->data[s->top]; }
int isEmptyStack(Stack *s) { return s->top == -1; }

// 定义队列
typedef struct {
    int data[MAX_SIZE * 2];
    int front;
    int rear;
} Queue;

void initQueue(Queue *q) { q->front = 0; q->rear = 0; }
void enqueue(Queue *q, int val) { q->data[q->rear++] = val; }

int main() {
    Stack s1, s2;
    initStack(&s1);
    initStack(&s2);
    Queue q;
    initQueue(&q);
    
    char str1[MAX_SIZE], str2[MAX_SIZE];
    // 读取两行车厢数据 (输入示例：631, 542)
    scanf("%s", str1);
    scanf("%s", str2);
    
    // 分别压入两个栈，保证大车厢在底部，小车厢在栈顶
    for (int i = 0; str1[i] != '\0'; i++) {
        push(&s1, str1[i] - '0');
    }
    for (int i = 0; str2[i] != '\0'; i++) {
        push(&s2, str2[i] - '0');
    }
    
    // 比较两个栈的栈顶元素，将较小的存入队列
    while (!isEmptyStack(&s1) && !isEmptyStack(&s2)) {
        if (peek(&s1) < peek(&s2)) {
            enqueue(&q, pop(&s1));
        } else {
            enqueue(&q, pop(&s2));
        }
    }
    
    // 如果某个栈还有剩余，全部移入队列
    while (!isEmptyStack(&s1)) {
        enqueue(&q, pop(&s1));
    }
    while (!isEmptyStack(&s2)) {
        enqueue(&q, pop(&s2));
    }
    
    // 输出队列内元素
    for (int i = q.front; i < q.rear; i++) {
        printf("%d ", q.data[i]); // 每个车厢号后面都有空格
    }
    printf("\n");
    
    return 0;
}