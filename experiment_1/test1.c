#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 定义图书结构体
typedef struct {
    char bookId[20];   // 书号
    char title[100];   // 书名
    char author[50];   // 作者
    int stock;         // 库存数量
} Book;

// 定义链表节点
typedef struct Node {
    Book data;
    struct Node *next;
} Node;

// 创建新节点
Node* CreateNode(Book book) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = book;
    newNode->next = NULL;
    return newNode;
}

// 在链表尾部插入图书信息
void InsertBook(Node **head, Book book) {
    Node* newNode = CreateNode(book);
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    Node* temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
}

// 根据书号查找图书信息
Node* FindBook(Node *head, char bookId[]) {
    Node* temp = head;
    while (temp != NULL) {
        if (strcmp(temp->data.bookId, bookId) == 0) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}

// 根据书号修改图书库存数量
int UpdateStock(Node *head, char bookId[], int newStock) {
    Node* target = FindBook(head, bookId);
    if (target != NULL) {
        target->data.stock = newStock;
        return 1;
    }
    return 0;
}

// 根据书号删除图书信息
int DeleteBook(Node **head, char bookId[]) {
    if (*head == NULL) return 0;
    
    Node *temp = *head, *prev = NULL;
    
    // 如果头结点就是要删除的节点
    if (strcmp(temp->data.bookId, bookId) == 0) {
        *head = temp->next;
        free(temp);
        return 1;
    }
    
    while (temp != NULL && strcmp(temp->data.bookId, bookId) != 0) {
        prev = temp;
        temp = temp->next;
    }
    
    // 未找到
    if (temp == NULL) return 0;
    
    prev->next = temp->next;
    free(temp);
    return 1;
}

// 遍历并输出所有图书信息
void TraverseList(Node *head) {
    Node* temp = head;
    while (temp != NULL) {
        printf("书号:%s,书名:%s,作者:%s,库存:%d\n",
               temp->data.bookId, temp->data.title, temp->data.author, temp->data.stock);
        temp = temp->next;
    }
}

int main() {
    Node* head = NULL;
    
    // 预置一些数据以便匹配示例逻辑 
    Book b1 = {"001", "C程序设计", "谭浩强", 10};
    Book b2 = {"002", "数据结构", "严蔚敏", 5};
    Book b3 = {"003", "计算机网络", "谢希仁", 12};
    InsertBook(&head, b1);
    InsertBook(&head, b2);
    InsertBook(&head, b3);

    // 接收四行输入
    char queryId[20], updateId[20], deleteId[20];
    int newStock;
    scanf("%s", queryId);       // 待查询书号
    scanf("%s", updateId);      // 待修改信息书号
    scanf("%d", &newStock);     // 待修改数量
    scanf("%s", deleteId);      // 待删除书号

    // 1. 查询
    printf("查找的图书信息:\n");
    Node* found = FindBook(head, queryId);
    if (found) {
        printf("书号:%s,书名:%s,作者:%s,库存:%d\n",
               found->data.bookId, found->data.title, found->data.author, found->data.stock);
    }

    // 2. 修改
    if (UpdateStock(head, updateId, newStock)) {
        printf("图书%s的库存数量已修改为%d!\n", updateId, newStock);
    }

    // 3. 删除
    if (DeleteBook(&head, deleteId)) {
        printf("图书%s删除成功!\n", deleteId);
    }

    // 4. 遍历
    printf("图书列表:\n");
    TraverseList(head);

    return 0;
}