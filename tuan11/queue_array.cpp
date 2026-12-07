// Queue - Dynamic Array implementation (circular buffer)
// Fundamentals of Programming - Nguyen Minh Huy
//
// Quy uoc:
//   - Khong OOP: struct chi chua du lieu, thao tac la ham tu do.
//   - Khong dung std::vector; bo nho cap phat bang malloc/free.
//   - Mang duoc dung vong (in/out quay lai dau) de khong phai dich phan tu.
//   - Kiem tra day, rong, con tro NULL va cap phat that bai.

#include <stdio.h>
#include <stdlib.h>

// ---------------------------------------------------------------- struct

struct Queue
{
    int *data;    // mang dong
    int capacity; // suc chua
    int in;       // vi tri se ghi tiep theo
    int out;      // vi tri phan tu dau tien
    int count;    // so phan tu hien co
};

// ---------------------------------------------------------------- prototypes

bool initQueue(Queue &q, int capacity);
void destroyQueue(Queue &q);
bool isEmpty(const Queue &q);
bool isFull(const Queue &q);
int  queueSize(const Queue &q);

bool growQueue(Queue &q, int newCapacity);
bool push(Queue &q, int value);
bool pop(Queue &q, int &out);
bool peek(const Queue &q, int &out);

void clearQueue(Queue &q);
void printQueue(const Queue &q);

// ---------------------------------------------------------------- basic

bool initQueue(Queue &q, int capacity)
{
    if (capacity < 1)
    {
        capacity = 1;
    }

    q.data = (int *)malloc(sizeof(int) * capacity);
    if (q.data == nullptr)
    {
        q.capacity = 0;
        q.in = 0;
        q.out = 0;
        q.count = 0;
        return false;
    }

    q.capacity = capacity;
    q.in = 0;
    q.out = 0;
    q.count = 0;
    return true;
}

void destroyQueue(Queue &q)
{
    free(q.data);
    q.data = nullptr;
    q.capacity = 0;
    q.in = 0;
    q.out = 0;
    q.count = 0;
}

bool isEmpty(const Queue &q)
{
    return q.count == 0;
}

bool isFull(const Queue &q)
{
    return q.data != nullptr && q.count >= q.capacity;
}

int queueSize(const Queue &q)
{
    return q.count;
}

// Mo rong mang vong: sao chep cac phan tu theo dung thu tu FIFO sang mang moi.
bool growQueue(Queue &q, int newCapacity)
{
    if (newCapacity <= q.capacity)
    {
        return true;
    }

    int *p = (int *)malloc(sizeof(int) * newCapacity);
    if (p == nullptr)
    {
        return false;
    }

    for (int i = 0; i < q.count; i++)
    {
        p[i] = q.data[(q.out + i) % q.capacity];
    }

    free(q.data);
    q.data = p;
    q.capacity = newCapacity;
    q.out = 0;
    q.in = q.count;
    return true;
}

// ---------------------------------------------------------------- operations

bool push(Queue &q, int value)
{
    if (q.data == nullptr)
    {
        if (!initQueue(q, 1))
        {
            return false;
        }
    }

    if (isFull(q))
    {
        int newCapacity = (q.capacity > 0) ? q.capacity * 2 : 1;
        if (!growQueue(q, newCapacity))
        {
            return false;
        }
    }

    q.data[q.in] = value;
    q.in = (q.in + 1) % q.capacity;
    q.count++;
    return true;
}

bool pop(Queue &q, int &out)
{
    if (isEmpty(q))
    {
        return false;
    }

    out = q.data[q.out];
    q.out = (q.out + 1) % q.capacity;
    q.count--;
    return true;
}

bool peek(const Queue &q, int &out)
{
    if (isEmpty(q))
    {
        return false;
    }

    out = q.data[q.out];
    return true;
}

void clearQueue(Queue &q)
{
    q.in = 0;
    q.out = 0;
    q.count = 0;
}

// In tu dau hang den cuoi hang.
void printQueue(const Queue &q)
{
    if (isEmpty(q))
    {
        printf("[rong]\n");
        return;
    }

    printf("dau [");
    for (int i = 0; i < q.count; i++)
    {
        printf("%d", q.data[(q.out + i) % q.capacity]);
        if (i + 1 < q.count)
        {
            printf(", ");
        }
    }
    printf("] cuoi  (size = %d/%d, in = %d, out = %d)\n",
           q.count, q.capacity, q.in, q.out);
}

// ---------------------------------------------------------------- main

static void printMenu()
{
    printf("\n===== QUEUE (DYNAMIC ARRAY) =====\n");
    printf("1. push      2. pop       3. peek\n");
    printf("4. isEmpty   5. isFull    6. size\n");
    printf("7. in        8. clear     0. thoat\n");
    printf("Chon: ");
}

int main()
{
    Queue q;
    if (!initQueue(q, 4))
    {
        printf("Khong the cap phat bo nho.\n");
        return 1;
    }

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
                else printf("Queue day hoac het bo nho.\n");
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
            printf(isFull(q) ? "Queue day.\n" : "Queue chua day.\n");
            break;
        case 6:
            printf("Size = %d, capacity = %d\n", queueSize(q), q.capacity);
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
