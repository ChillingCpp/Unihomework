// Practice 10.2 - Singly Linked List
// Fundamentals of Programming - Nguyen Minh Huy
//
// Yeu cau:
//   - Them node moi nhung giu thu tu (tang dan).
//   - Dao nguoc danh sach.
//   - Dao nguoc tung nhom K node.
//   - Xoa node trung lap (giu lai 1 node).
//   - Xoa node thu k tinh tu cuoi.
//   - Kiem tra danh sach doi xung.
//
// Quy uoc: khong OOP, struct chi chua du lieu, khong dung std::vector.

#include <stdio.h>
#include <stdlib.h>

// ---------------------------------------------------------------- struct

struct Node
{
    int data;
    Node *next;
};

struct SList
{
    Node *head;
    int size;
};

// ---------------------------------------------------------------- prototypes

void initList(SList &l);
bool isEmpty(const SList &l);
int  sizeOf(const SList &l);
Node *createNode(int value);

bool insertSorted(SList &l, int value);
void insertTail(SList &l, int value);
void clearList(SList &l);

Node *reverseNodes(Node *head);
void reverseList(SList &l);
void reverseKGroup(SList &l, int k);

int  removeDuplicates(SList &l);
bool removeKthFromTail(SList &l, int k, int &out);

bool isSymmetric(SList &l);

Node *find(const SList &l, int value);
void printList(const SList &l);

// ---------------------------------------------------------------- basic

void initList(SList &l)
{
    l.head = nullptr;
    l.size = 0;
}

bool isEmpty(const SList &l)
{
    return l.head == nullptr;
}

int sizeOf(const SList &l)
{
    return l.size;
}

// Tra ve NULL neu cap phat that bai.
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

void insertTail(SList &l, int value)
{
    Node *p = createNode(value);
    if (p == nullptr)
    {
        return;
    }

    if (l.head == nullptr)
    {
        l.head = p;
    }
    else
    {
        Node *cur = l.head;
        while (cur->next != nullptr)
        {
            cur = cur->next;
        }
        cur->next = p;
    }
    l.size++;
}

// Chen giu thu tu tang dan; phan tu bang nhau duoc giu lai (de bai xoa trung sau).
bool insertSorted(SList &l, int value)
{
    Node *p = createNode(value);
    if (p == nullptr)
    {
        return false;
    }

    // Chen vao dau khi danh sach rong hoac value nho hon phan tu dau.
    if (l.head == nullptr || value < l.head->data)
    {
        p->next = l.head;
        l.head = p;
        l.size++;
        return true;
    }

    Node *cur = l.head;
    while (cur->next != nullptr && cur->next->data < value)
    {
        cur = cur->next;
    }

    p->next = cur->next;
    cur->next = p;
    l.size++;
    return true;
}

void clearList(SList &l)
{
    Node *cur = l.head;
    while (cur != nullptr)
    {
        Node *next = cur->next;
        free(cur);
        cur = next;
    }
    l.head = nullptr;
    l.size = 0;
}

Node *find(const SList &l, int value)
{
    for (Node *cur = l.head; cur != nullptr; cur = cur->next)
    {
        if (cur->data == value)
        {
            return cur;
        }
    }
    return nullptr;
}

void printList(const SList &l)
{
    if (l.head == nullptr)
    {
        printf("[rong]\n");
        return;
    }

    printf("[");
    for (Node *cur = l.head; cur != nullptr; cur = cur->next)
    {
        printf("%d", cur->data);
        if (cur->next != nullptr)
        {
            printf(" -> ");
        }
    }
    printf("]\n");
}

// ---------------------------------------------------------------- reverse

// Dao nguoc mot chuoi node, tra ve head moi. Khong dung de quy.
Node *reverseNodes(Node *head)
{
    Node *prev = nullptr;
    Node *cur = head;

    while (cur != nullptr)
    {
        Node *next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }

    return prev;
}

void reverseList(SList &l)
{
    l.head = reverseNodes(l.head);
}

// Dao nguoc tung nhom k node. Nhom cuoi khong du k node thi giu nguyen.
void reverseKGroup(SList &l, int k)
{
    if (l.head == nullptr || l.head->next == nullptr || k <= 1)
    {
        return;
    }

    Node dummy;            // node gia, khong cap phat dong
    dummy.data = 0;
    dummy.next = l.head;

    Node *groupPrev = &dummy;

    while (true)
    {
        // Tim node thu k trong nhom hien tai.
        Node *kth = groupPrev;
        for (int i = 0; i < k && kth != nullptr; i++)
        {
            kth = kth->next;
        }

        if (kth == nullptr)
        {
            break; // khong du k node -> ket thuc
        }

        Node *groupNext = kth->next;
        Node *first = groupPrev->next;

        // Dao nguoc doan [first .. kth].
        Node *prev = groupNext;
        Node *cur = first;
        while (cur != groupNext)
        {
            Node *next = cur->next;
            cur->next = prev;
            prev = cur;
            cur = next;
        }

        // Noi lai: groupPrev -> kth ... first -> groupNext.
        groupPrev->next = kth;
        groupPrev = first; // first tro thanh node cuoi cua nhom
    }

    l.head = dummy.next;
}

// ---------------------------------------------------------------- remove

// Xoa node trung lap, giu lai lan xuat hien dau tien.
// Tra ve so node da xoa.
int removeDuplicates(SList &l)
{
    int removed = 0;

    for (Node *cur = l.head; cur != nullptr; cur = cur->next)
    {
        Node *prev = cur;
        Node *p = cur->next;

        while (p != nullptr)
        {
            if (p->data == cur->data)
            {
                prev->next = p->next;
                Node *victim = p;
                p = p->next;
                free(victim);
                l.size--;
                removed++;
            }
            else
            {
                prev = p;
                p = p->next;
            }
        }
    }

    return removed;
}

// Xoa node thu k tinh tu cuoi (k = 1 la node cuoi).
// Tra ve false neu k <= 0, danh sach rong hoac k > size.
bool removeKthFromTail(SList &l, int k, int &out)
{
    if (l.head == nullptr || k <= 0 || k > l.size)
    {
        return false;
    }

    Node dummy;
    dummy.data = 0;
    dummy.next = l.head;

    Node *fast = &dummy;
    Node *slow = &dummy;

    // fast di truoc k buoc
    for (int i = 0; i < k && fast != nullptr; i++)
    {
        fast = fast->next;
    }

    if (fast == nullptr)
    {
        return false;
    }

    // Keo fast den cuoi; slow dung ngay truoc node can xoa.
    while (fast->next != nullptr)
    {
        fast = fast->next;
        slow = slow->next;
    }

    Node *victim = slow->next;
    if (victim == nullptr)
    {
        return false;
    }

    out = victim->data;
    slow->next = victim->next;
    free(victim);
    l.size--;

    l.head = dummy.next;
    return true;
}

// ---------------------------------------------------------------- symmetric

// Kiem tra doi xung: tim giua, dao nua sau, so sanh, roi khoi phuc lai danh sach.
bool isSymmetric(SList &l)
{
    if (l.head == nullptr || l.head->next == nullptr)
    {
        return true;
    }

    // Tim node cuoi cua nua dau.
    Node *slow = l.head;
    Node *fast = l.head;
    while (fast->next != nullptr && fast->next->next != nullptr)
    {
        slow = slow->next;
        fast = fast->next->next;
    }

    Node *second = slow->next;
    slow->next = nullptr;

    Node *reversed = reverseNodes(second);

    bool ok = true;
    Node *a = l.head;
    Node *b = reversed;
    while (b != nullptr)
    {
        if (a == nullptr || a->data != b->data)
        {
            ok = false;
            break;
        }
        a = a->next;
        b = b->next;
    }

    // Khoi phuc nguyen trang danh sach.
    slow->next = reverseNodes(reversed);
    return ok;
}

// ---------------------------------------------------------------- main

static void printMenu()
{
    printf("\n===== SINGLY LINKED LIST =====\n");
    printf(" 1. Them giu thu tu      2. Them vao cuoi\n");
    printf(" 3. Dao nguoc            4. Dao nguoc K node\n");
    printf(" 5. Xoa trung lap        6. Xoa node thu k tu cuoi\n");
    printf(" 7. Kiem tra doi xung    8. In danh sach\n");
    printf(" 9. Kich thuoc           10. Xoa toan bo\n");
    printf(" 0. Thoat\n");
    printf("Chon: ");
}

int main()
{
    SList l;
    initList(l);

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
        int k = 0;
        int out = 0;

        switch (choice)
        {
        case 1:
            printf("Gia tri: ");
            if (scanf("%d", &value) == 1)
            {
                if (!insertSorted(l, value)) printf("Cap phat that bai.\n");
            }
            break;
        case 2:
            printf("Gia tri: ");
            if (scanf("%d", &value) == 1) insertTail(l, value);
            break;
        case 3:
            reverseList(l);
            printf("Da dao nguoc.\n");
            break;
        case 4:
            printf("K = ");
            if (scanf("%d", &k) == 1)
            {
                if (k <= 1) printf("K phai > 1, khong thay doi.\n");
                else
                {
                    reverseKGroup(l, k);
                    printf("Da dao nguoc tung nhom %d node.\n", k);
                }
            }
            break;
        case 5:
            printf("Da xoa %d node trung lap.\n", removeDuplicates(l));
            break;
        case 6:
            printf("k (1 = node cuoi) = ");
            if (scanf("%d", &k) == 1)
            {
                if (removeKthFromTail(l, k, out)) printf("Da xoa: %d\n", out);
                else printf("k khong hop le.\n");
            }
            break;
        case 7:
            printf(isSymmetric(l) ? "Doi xung.\n" : "Khong doi xung.\n");
            break;
        case 8:
            printList(l);
            break;
        case 9:
            printf("Kich thuoc: %d\n", sizeOf(l));
            break;
        case 10:
            clearList(l);
            printf("Da xoa toan bo.\n");
            break;
        case 0:
            break;
        default:
            printf("Lua chon khong hop le.\n");
            break;
        }
    }

    clearList(l);
    printf("Ket thuc chuong trinh.\n");
    return 0;
}
