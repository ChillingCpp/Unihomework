// Stack - Singly Linked List implementation
// Fundamentals of Programming - Nguyen Minh Huy
//
// Quy uoc:
//   - Khong OOP: struct chi chua du lieu, thao tac la ham tu do.
//   - Khong dung std::vector; bo nho cap phat bang malloc/free.
//   - Kiem tra con tro NULL, stack rong va cap phat that bai.

#include <stdio.h>
#include <stdlib.h>

// ---------------------------------------------------------------- struct

struct Node
{
    int data;
    Node *next;
};

struct Stack
{
    Node *top; // NULL neu rong
    int count;
};

// ---------------------------------------------------------------- prototypes

void initStack(Stack &s);
void destroyStack(Stack &s);
bool isEmpty(const Stack &s);
bool isFull(const Stack &s);
int  stackSize(const Stack &s);

Node *createNode(int value);
bool push(Stack &s, int value);
bool pop(Stack &s, int &out);
bool peek(const Stack &s, int &out);

void clearStack(Stack &s);
void printStack(const Stack &s);

// ---------------------------------------------------------------- basic

void initStack(Stack &s)
{
    s.top = nullptr;
    s.count = 0;
}

void destroyStack(Stack &s)
{
    clearStack(s);
}

bool isEmpty(const Stack &s)
{
    return s.top == nullptr;
}

// Linked list khong co gioi han cung; chi "day" khi het bo nho,
// va truong hop do da duoc bao qua gia tri tra ve cua push.
bool isFull(const Stack &s)
{
    (void)s;
    return false;
}

int stackSize(const Stack &s)
{
    return s.count;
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

// Them vao dau danh sach (dinh stack).
bool push(Stack &s, int value)
{
    Node *p = createNode(value);
    if (p == nullptr)
    {
        return false;
    }

    p->next = s.top;
    s.top = p;
    s.count++;
    return true;
}

// Lay phan tu dinh va giai phong node.
bool pop(Stack &s, int &out)
{
    if (isEmpty(s))
    {
        return false;
    }

    Node *victim = s.top;
    out = victim->data;

    s.top = victim->next;
    free(victim);
    s.count--;
    return true;
}

bool peek(const Stack &s, int &out)
{
    if (isEmpty(s))
    {
        return false;
    }

    out = s.top->data;
    return true;
}

void clearStack(Stack &s)
{
    Node *cur = s.top;
    while (cur != nullptr)
    {
        Node *next = cur->next;
        free(cur);
        cur = next;
    }
    s.top = nullptr;
    s.count = 0;
}

void printStack(const Stack &s)
{
    if (isEmpty(s))
    {
        printf("[rong]\n");
        return;
    }

    printf("dinh [");
    for (Node *cur = s.top; cur != nullptr; cur = cur->next)
    {
        printf("%d", cur->data);
        if (cur->next != nullptr)
        {
            printf(", ");
        }
    }
    printf("] day  (size = %d)\n", s.count);
}

// ---------------------------------------------------------------- main

static void printMenu()
{
    printf("\n===== STACK (LINKED LIST) =====\n");
    printf("1. push      2. pop       3. peek\n");
    printf("4. isEmpty   5. isFull    6. size\n");
    printf("7. in        8. clear     0. thoat\n");
    printf("Chon: ");
}

int main()
{
    Stack s;
    initStack(s);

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
                if (push(s, value)) printf("Da push %d.\n", value);
                else printf("Het bo nho.\n");
            }
            break;
        case 2:
            if (pop(s, value)) printf("Da pop %d.\n", value);
            else printf("Stack rong.\n");
            break;
        case 3:
            if (peek(s, value)) printf("Dinh = %d.\n", value);
            else printf("Stack rong.\n");
            break;
        case 4:
            printf(isEmpty(s) ? "Stack rong.\n" : "Stack khong rong.\n");
            break;
        case 5:
            printf(isFull(s) ? "Stack day.\n" : "Stack khong bao gio day (chi het bo nho).\n");
            break;
        case 6:
            printf("Size = %d\n", stackSize(s));
            break;
        case 7:
            printStack(s);
            break;
        case 8:
            clearStack(s);
            printf("Da clear.\n");
            break;
        case 0:
            break;
        default:
            printf("Lua chon khong hop le.\n");
            break;
        }
    }

    destroyStack(s);
    printf("Ket thuc chuong trinh.\n");
    return 0;
}
