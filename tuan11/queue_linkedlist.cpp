// Queue - Singly Linked List implementation
// Fundamentals of Programming - Nguyen Minh Huy
//
// Quy uoc:
//   - Khong OOP: struct chi chua du lieu, thao tac la ham tu do.
//   - Khong dung std::vector; bo nho cap phat bang malloc/free.
//   - Kiem tra con tro NULL, queue rong va cap phat that bai.
//   - head = dau hang (pop), tail = cuoi hang (push).

#include <stdio.h>
#include <stdlib.h>

// ---------------------------------------------------------------- struct

struct Node
{
    int data;
    Node *next;
};

struct Queue
{
    Node *head;
    Node *tail;
    int count;
};

// ---------------------------------------------------------------- prototypes

void initQueue(Queue &q);
void destroyQueue(Queue &q);
bool isEmpty(const Queue &q);
bool isFull(const Queue &q);
int  queueSize(const Queue &q);

Node *createNode(int value);
bool push(Queue &q, int value);
bool pop(Queue &q, int &out);
bool peek(const Queue &q, int &out);

void clearQueue(Queue &q);
void printQueue(const Queue &q);

// ---------------------------------------------------------------- basic

void initQueue(Queue &q)
{
    q.head = nullptr;
    q.tail = nullptr;
    q.count = 0;
}

void destroyQueue(Queue &q)
{
    clearQueue(q);
}

bool isEmpty(const Queue &q)
{
    return q.head == nullptr;
}

// Linked list khong gioi han cung; chi het bo nho khi cap phat that bai.
bool isFull(const Queue &q)
{
    (void)q;
    return false;
}

int queueSize(const Queue &q)
{
    return q.count;
}

Node *createNode(int value)
{
    Node *p = (Node *)malloc(sizeof(Node));
    if (p == nullptr)
    {
        return nullptr;
    }
    p->data = value;
    p->next = nullptr;
    return p;
}

// ---------------------------------------------------------------- operations

// Them vao cuoi hang.
bool push(Queue &q, int value)
{
    Node *p = createNode(value);
    if (p == nullptr)
    {
        return false;
    }

    if (q.tail != nullptr)
    {
        q.tail->next = p;
    }
    else
    {
        q.head = p; // queue dang rong
    }

    q.tail = p;
    q.count++;
    return true;
}

// Lay phan tu dau hang.
bool pop(Queue &q, int &out)
{
    if (isEmpty(q))
    {
        return false;
    }

    Node *victim = q.head;
    out = victim->data;

    q.head = victim->next;
    free(victim);

    if (q.head == nullptr)
    {
        q.tail = nullptr; // vua lay phan tu cuoi cung
    }

    q.count--;
    return true;
}

bool peek(const Queue &q, int &out)
{
    if (isEmpty(q))
    {
        return false;
    }

    out = q.head->data;
    return true;
}

void clearQueue(Queue &q)
{
    Node *cur = q.head;
    while (cur != nullptr)
    {
        Node *next = cur->next;
        free(cur);
        cur = next;
    }
    q.head = nullptr;
    q.tail = nullptr;
    q.count = 0;
}

void printQueue(const Queue &q)
{
    if (isEmpty(q))
    {
        printf("[rong]\n");
        return;
    }

    printf("dau [");
    for (Node *cur = q.head; cur != nullptr; cur = cur->next)
    {
        printf("%d", cur->data);
        if (cur->next != nullptr)
        {
            printf(", ");
        }
    }
    printf("] cuoi  (size = %d)\n", q.count);
}

// ---------------------------------------------------------------- main

static void printMenu()
{
    printf("\n===== QUEUE (LINKED LIST) =====\n");
    printf("1. push      2. pop       3. peek\n");
    printf("4. isEmpty   5. isFull    6. size\n");
    printf("7. in        8. clear     0. thoat\n");
    printf("Chon: ");
}

int main()
{
    Queue q;
    initQueue(q);

    int choice = -1;
    while (choice != 0)
    {
        printMenu();
        if (scanf("%d", &choice) != 1)
        {
            printf("Du lieu nhap khong hop le.\n");
            break;
        }

        int value = 0;
        switch (choice)
        {
        case 1:
            printf("Gia tri: ");
            if (scanf("%d", &value) == 1)
            {
                if (push(q, value)) printf("Da push %d.\n", value);
                else printf("Het bo nho.\n");
            }
            break;
        case 2:
            if (pop(q, value)) printf("Da pop %d.\n", value);
            else printf("Queue rong.\n");
            break;
        case 3:
            if (peek(q, value)) printf("Dau hang = %d.\n", value);
            else printf("Queue rong.\n");
            break;
        case 4:
            printf(isEmpty(q) ? "Queue rong.\n" : "Queue khong rong.\n");
            break;
        case 5:
            printf(isFull(q) ? "Queue day.\n" : "Queue khong bao gio day (chi het bo nho).\n");
            break;
        case 6:
            printf("Size = %d\n", queueSize(q));
            break;
        case 7:
            printQueue(q);
            break;
        case 8:
            clearQueue(q);
            printf("Da clear.\n");
            break;
        case 0:
            break;
        default:
            printf("Lua chon khong hop le.\n");
            break;
        }
    }

    destroyQueue(q);
    printf("Ket thuc chuong trinh.\n");
    return 0;
}
