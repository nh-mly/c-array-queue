#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// 定义队列结构体
#define MAXSIZE 5  
typedef int ElemType;  
typedef struct {
    ElemType data[MAXSIZE];  
    int front;               
    int rear;                
} SqQueue;

//  初始化队列
bool InitQueue(SqQueue *q) {
    if (q == NULL) return false;
    q->front = q->rear = 0;  
    return true;
}

//  判断队列是否为空
bool IsEmpty(SqQueue *q) {
    if (q == NULL) return true;
    return q->front == q->rear;
}

// 判断队列是否为满
bool IsFull(SqQueue *q) {
    if (q == NULL) return true;
    return (q->rear + 1) % MAXSIZE == q->front;
}

// 入队操作（队尾插入）
bool EnQueue(SqQueue *q, ElemType val) {
    if (q == NULL || IsFull(q)) {
        printf("队列满，无法入队！\n");
        return false;
    }
    q->rear = (q->rear + 1) % MAXSIZE;  
    q->data[q->rear] = val;             
    return true;
}

// 出队操作（队头删除，返回被删除元素）
bool DeQueue(SqQueue *q, ElemType *val) {
    if (q == NULL || IsEmpty(q) || val == NULL) {
        printf("队列空，无法出队！\n");
        return false;
    }
    q->front = (q->front + 1) % MAXSIZE;  
    *val = q->data[q->front];             
    return true;
}

// 6. 获取队头元素（不删除）
bool GetFront(SqQueue *q, ElemType *val) {
    if (q == NULL || IsEmpty(q) || val == NULL) {
        printf("队列空，无队头元素！\n");
        return false;
    }
    *val = q->data[(q->front + 1) % MAXSIZE];  
    return true;
}

// 7. 遍历队列（从队头到队尾）
void TraverseQueue(SqQueue *q) {
    if (q == NULL || IsEmpty(q)) {
        printf("队列为空！\n");
        return;
    }
    printf("队列元素（队头→队尾）：");
    int i = (q->front + 1) % MAXSIZE;  // 从队头开始
    while (i != (q->rear + 1) % MAXSIZE) {  // 遍历到队尾
        printf("%d ", q->data[i]);
        i = (i + 1) % MAXSIZE;
    }
    printf("\n");
}

// 8. 销毁队列（数组队列无需释放内存，重置指针即可）
void DestroyQueue(SqQueue *q) {
    if (q == NULL) return;
    q->front = q->rear = 0;
    printf("队列已销毁！\n");
}

// 主函数测试
int main() {
    SqQueue q;
    ElemType val;

    // 初始化
    InitQueue(&q);
    TraverseQueue(&q);

    // 入队
    EnQueue(&q, 10);
    EnQueue(&q, 20);
    EnQueue(&q, 30);
    EnQueue(&q, 40);
    EnQueue(&q, 50); 
    TraverseQueue(&q);

    // 取队头
    GetFront(&q, &val);
    printf("队头元素：%d\n", val);

    // 出队
    DeQueue(&q, &val);
    printf("出队元素：%d\n", val);
    TraverseQueue(&q);

    // 再次入队
    EnQueue(&q, 50);
    TraverseQueue(&q);

    // 销毁
    DestroyQueue(&q);
    TraverseQueue(&q);

    return 0;
}