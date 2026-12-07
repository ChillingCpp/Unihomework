// Practice 10.2 - Singly Linked List (khong OOP, khong std::vector)
#include <stdio.h>
#include <stdlib.h>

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

// Function Declaration
void initList(SList &l);
Node *createNode(int value);

bool insertSorted(SList &l, int value);
void clearList(SList &l);

Node *reverseNodes(Node *head);
void reverseList(SList &l);
void reverseKGroup(SList &l, int k);

int removeDuplicates(SList &l);
bool removeKthFromTail(SList &l, int k, int &out);

bool isSymmetric(SList &l);

void printList(const SList &l);

// Function implementation
void initList(SList &l)
{
	l.head = nullptr;
	l.size = 0;
}

Node *createNode(int value)
{
	Node *p = (Node *)malloc(sizeof(Node));
	if (p == nullptr)
		return nullptr;
	p->data = value;
	p->next = nullptr;
	return p;
}
// Chen giu thu tu tang dan; phan tu bang nhau duoc giu lai.
bool insertSorted(SList &l, int value)
{
	Node *p = createNode(value);
	if (p == nullptr)
		return false;

	if (l.head == nullptr || value < l.head->data)
	{
		p->next = l.head;
		l.head = p;
		l.size++;
		return true;
	}

	Node *cur = l.head;
	while (cur->next != nullptr && cur->next->data < value)
		cur = cur->next;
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
			printf(" -> ");
	}
	printf("]\n");
}

// Dao nguoc mot chuoi node, tra ve head moi. Khong dung de quy.
Node *reverseNodes(Node *head)
{
	Node *prev = nullptr, *cur = head;
	while (cur != nullptr)
	{
		Node *next = cur->next;
		cur->next = prev;
		prev = cur;
		cur = next;
	}
	return prev;
}

void reverseList(SList &l) { l.head = reverseNodes(l.head); }

// Dao nguoc tung nhom k node; nhom cuoi khong du k node thi giu nguyen.
void reverseKGroup(SList &l, int k)
{
	if (l.head == nullptr || l.head->next == nullptr || k <= 1)
		return;

	Node dummy;
	dummy.data = 0;
	dummy.next = l.head;
	Node *groupPrev = &dummy;

	while (true)
	{
		Node *kth = groupPrev;
		for (int i = 0; i < k && kth != nullptr; i++)
			kth = kth->next;
		if (kth == nullptr)
			break; // khong du k node

		Node *groupNext = kth->next, *first = groupPrev->next;
		Node *prev = groupNext, *cur = first;
		while (cur != groupNext)
		{
			Node *next = cur->next;
			cur->next = prev;
			prev = cur;
			cur = next;
		}
		groupPrev->next = kth;
		groupPrev = first;
	}
	l.head = dummy.next;
}

// Xoa node trung lap, giu lai lan xuat hien dau tien.
int removeDuplicates(SList &l)
{
	int removed = 0;
	for (Node *cur = l.head; cur != nullptr; cur = cur->next)
	{
		Node *prev = cur, *p = cur->next;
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

// Xoa node thu k tinh tu tail ve head: tail la k = 1.
// Vi tri tu head (1-based) = size - k + 1.
bool removeKthFromTail(SList &l, int k, int &out)
{
	if (l.head == nullptr || k <= 0 || k > l.size)
		return false;

	int pos = l.size - k + 1; // 1 .. size
	Node dummy;
	dummy.data = 0;
	dummy.next = l.head;
	Node *prev = &dummy;

	for (int i = 1; i < pos; i++)
		prev = prev->next;

	Node *victim = prev->next;
	if (victim == nullptr)
		return false;

	out = victim->data;
	prev->next = victim->next;
	free(victim);
	l.size--;
	l.head = dummy.next;
	return true;
}

// Kiem tra doi xung: tim giua, dao nua sau, so sanh, roi khoi phuc.
bool isSymmetric(SList &l)
{
	if (l.head == nullptr || l.head->next == nullptr)
		return true;

	Node *slow = l.head, *fast = l.head;
	while (fast->next != nullptr && fast->next->next != nullptr)
	{
		slow = slow->next;
		fast = fast->next->next;
	}

	Node *second = slow->next;
	slow->next = nullptr;
	Node *reversed = reverseNodes(second);

	bool ok = true;
	Node *a = l.head, *b = reversed;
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

	slow->next = reverseNodes(reversed); // khoi phuc nguyen trang
	return ok;
}

// ---------------------------------------------------------------- main
static void printMenu()
{
	printf("\n===== SINGLY LINKED LIST =====\n");
	printf(" 1. Them giu thu tu      2. Dao nguoc\n");
	printf(" 3. Dao nguoc K node     4. Xoa trung lap\n");
	printf(" 5. Xoa node thu k tu cuoi\n");
	printf(" 6. Kiem tra doi xung    7. In danh sach\n");
	printf(" 8. Kich thuoc           9. Xoa toan bo\n");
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

		int value = 0, k = 0, out = 0;
		switch (choice)
		{
		case 1:
			printf("Gia tri: ");
			if (scanf("%d", &value) == 1 && !insertSorted(l, value))
				printf("Cap phat that bai.\n");
			break;
		case 2:
			reverseList(l);
			printf("Da dao nguoc.\n");
			break;
		case 3:
			printf("K = ");
			if (scanf("%d", &k) == 1)
			{
				if (k <= 1)
					printf("K phai > 1, khong thay doi.\n");
				else
				{
					reverseKGroup(l, k);
					printf("Da dao nguoc tung nhom %d node.\n", k);
				}
			}
			break;
		case 4:
			printf("Da xoa %d node trung lap.\n", removeDuplicates(l));
			break;
		case 5:
			printf("k (1 = node cuoi) = ");
			if (scanf("%d", &k) == 1)
			{
				if (removeKthFromTail(l, k, out))
					printf("Da xoa: %d\n", out);
				else
					printf("k khong hop le.\n");
			}
			break;
		case 6:
			printf(isSymmetric(l) ? "Doi xung.\n" : "Khong doi xung.\n");
			break;
		case 7:
			printList(l);
			break;
		case 8:
			printf("Kich thuoc: %d\n", l.size);
			break;
		case 9:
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
