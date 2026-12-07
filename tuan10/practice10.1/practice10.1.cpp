#include <stdio.h>
#include <stdlib.h>

struct DNode
{
	int data;
	DNode *prev;
	DNode *next;
};

struct DList
{
	DNode *head;
	DNode *tail;
	int size;
};

// Function Declaration

void initList(DList &l);
bool isEmpty(const DList &l);
int sizeOf(const DList &l);
DNode *createNode(int value);

void insertHead(DList &l, int value);
void insertTail(DList &l, int value);
bool insertAt(DList &l, int index, int value);

bool removeHead(DList &l, int &out);
bool removeTail(DList &l, int &out);
bool removeAt(DList &l, int index, int &out);
void clearList(DList &l);

DNode *getNode(const DList &l, int index);
bool getValueAt(const DList &l, int index, int &out);
bool setAt(DList &l, int index, int value);
DNode *find(const DList &l, int value);
int indexOf(const DList &l, int value);


void printForward(const DList &l);
void printBackward(const DList &l);

// Function implementation

void initList(DList &l)
{
	l.head = nullptr;
	l.tail = nullptr;
	l.size = 0;
}

bool isEmpty(const DList &l) { return l.head == nullptr; }

int sizeOf(const DList &l) { return l.size; }

// Tra ve NULL neu cap phat that bai.
DNode *createNode(int value)
{
	DNode *p = (DNode *)malloc(sizeof(DNode));
	if (p == nullptr)
		return nullptr;
	
	p->data = value;
	p->prev = nullptr;
	p->next = nullptr;
	return p;
}

// ---------------------------------------------------------------- insert

void insertHead(DList &l, int value)
{
	DNode *p = createNode(value);
	if (p == nullptr)
		return;

	p->next = l.head;
	if (l.head != nullptr)
		l.head->prev = p;
	else
		l.tail = p; // danh sach dang rong
	
	l.head = p;
	l.size++;
}

void insertTail(DList &l, int value)
{
	DNode *p = createNode(value);
	if (p == nullptr)
		return;

	p->prev = l.tail;
	if (l.tail != nullptr)
		l.tail->next = p;
	else
		l.head = p; // danh sach dang rong
	l.tail = p;
	l.size++;
}

// index hop le: 0 .. size  (index == size la chen vao cuoi)
bool insertAt(DList &l, int index, int value)
{
	if (index < 0 || index > l.size)
		return false;
	if (index == 0)
	{
		insertHead(l, value);
		return l.size > 0;
	}
	if (index == l.size)
	{
		insertTail(l, value);
		return l.size > 0;
	}

	DNode *cur = getNode(l, index);
	if (cur == nullptr)
		return false;


	DNode *p = createNode(value);
	if (p == nullptr)
		return false;

	p->next = cur;
	p->prev = cur->prev;
	cur->prev->next = p;
	cur->prev = p;
	l.size++;
	return true;
}

// ---------------------------------------------------------------- remove

bool removeHead(DList &l, int &out)
{
	if (l.head == nullptr)
	{
		return false;
	}

	DNode *p = l.head;
	out = p->data;

	l.head = p->next;
	if (l.head != nullptr)
	{
		l.head->prev = nullptr;
	}
	else
	{
		l.tail = nullptr; // da xoa phan tu cuoi cung
	}

	free(p);
	l.size--;
	return true;
}

bool removeTail(DList &l, int &out)
{
	if (l.tail == nullptr)
	{
		return false;
	}

	DNode *p = l.tail;
	out = p->data;

	l.tail = p->prev;
	if (l.tail != nullptr)
	{
		l.tail->next = nullptr;
	}
	else
	{
		l.head = nullptr;
	}

	free(p);
	l.size--;
	return true;
}

bool removeAt(DList &l, int index, int &out)
{
	DNode *p = getNode(l, index);
	if (p == nullptr)
	{
		return false;
	}

	out = p->data;

	if (p->prev != nullptr)
	{
		p->prev->next = p->next;
	}
	else
	{
		l.head = p->next;
	}

	if (p->next != nullptr)
	{
		p->next->prev = p->prev;
	}
	else
	{
		l.tail = p->prev;
	}

	free(p);
	l.size--;
	return true;
}
void clearList(DList &l)
{
	DNode *cur = l.head;
	while (cur != nullptr)
	{
		DNode *next = cur->next;
		free(cur);
		cur = next;
	}
	l.head = nullptr;
	l.tail = nullptr;
	l.size = 0;
}

// ---------------------------------------------------------------- access

// Tra ve NULL neu index khong hop le.
DNode *getNode(const DList &l, int index)
{
	if (index < 0 || index >= l.size)
	{
		return nullptr;
	}

	// Chon chieu di ngan hon.
	if (index < l.size / 2)
	{
		DNode *cur = l.head;
		for (int i = 0; i < index && cur != nullptr; i++)
		{
			cur = cur->next;
		}
		return cur;
	}
	else
	{
		DNode *cur = l.tail;
		for (int i = l.size - 1; i > index && cur != nullptr; i--)
		{
			cur = cur->prev;
		}
		return cur;
	}
}

bool getValueAt(const DList &l, int index, int &out)
{
	DNode *p = getNode(l, index);
	if (p == nullptr)
	{
		return false;
	}
	out = p->data;
	return true;
}

bool setAt(DList &l, int index, int value)
{
	DNode *p = getNode(l, index);
	if (p == nullptr)
	{
		return false;
	}
	p->data = value;
	return true;
}

DNode *find(const DList &l, int value)
{
	DNode *cur = l.head;
	while (cur != nullptr)
	{
		if (cur->data == value)
		{
			return cur;
		}
		cur = cur->next;
	}
	return nullptr;
}

// Tra ve -1 neu khong tim thay.
int indexOf(const DList &l, int value)
{
	int index = 0;
	for (DNode *cur = l.head; cur != nullptr; cur = cur->next, index++)
	{
		if (cur->data == value)
		{
			return index;
		}
	}
	return -1;
}

// ---------------------------------------------------------------- utilities

void printForward(const DList &l)
{
	if (l.head == nullptr)
	{
		printf("[rong]\n");
		return;
	}

	printf("[");
	for (DNode *cur = l.head; cur != nullptr; cur = cur->next)
	{
		printf("%d", cur->data);
		if (cur->next != nullptr)
		{
			printf(" <-> ");
		}
	}
	printf("]\n");
}

void printBackward(const DList &l)
{
	if (l.tail == nullptr)
	{
		printf("[rong]\n");
		return;
	}

	printf("[");
	for (DNode *cur = l.tail; cur != nullptr; cur = cur->prev)
	{
		printf("%d", cur->data);
		if (cur->prev != nullptr)
		{
			printf(" <-> ");
		}
	}
	printf("]\n");
}

// ---------------------------------------------------------------- main

static void printMenu()
{
	printf("\n===== DOUBLY LINKED LIST =====\n");
	printf(" 1. Chen dau              2. Chen cuoi\n");
	printf(" 3. Chen tai vi tri       4. Chen giu thu tu\n");
	printf(" 5. Xoa dau               6. Xoa cuoi\n");
	printf(" 7. Xoa tai vi tri        8. Xoa moi gia tri\n");
	printf(" 9. Tim vi tri            10. Lay phan tu\n");
	printf("11. Sua phan tu           12. Dao nguoc\n");
	printf("13. Kiem tra doi xung     14. In xuoi\n");
	printf("15. In nguoc              16. Kich thuoc\n");
	printf("17. Xoa toan bo           0. Thoat\n");
	printf("Chon: ");
}

int main()
{
	DList l;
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
		int index = 0;
		int out = 0;

		switch (choice)
		{
		case 1:
			printf("Gia tri: ");
			if (scanf("%d", &value) == 1)
				insertHead(l, value);
			break;
		case 2:
			printf("Gia tri: ");
			if (scanf("%d", &value) == 1)
				insertTail(l, value);
			break;
		case 3:
			printf("Vi tri (0..%d) va gia tri: ", l.size);
			if (scanf("%d %d", &index, &value) == 2)
			{
				if (!insertAt(l, index, value))
				{
					printf("Vi tri khong hop le hoac cap phat that bai.\n");
				}
			}
			break;
		case 4:
			printf("Gia tri: ");
			if (scanf("%d", &value) == 1)
				insertSorted(l, value);
			break;
		case 5:
			if (removeHead(l, out))
				printf("Da xoa: %d\n", out);
			else
				printf("Danh sach rong.\n");
			break;
		case 6:
			if (removeTail(l, out))
				printf("Da xoa: %d\n", out);
			else
				printf("Danh sach rong.\n");
			break;
		case 7:
			printf("Vi tri (0..%d): ", l.size - 1);
			if (scanf("%d", &index) == 1)
			{
				if (removeAt(l, index, out))
					printf("Da xoa: %d\n", out);
				else
					printf("Vi tri khong hop le.\n");
			}
			break;
		case 8:
			printf("Gia tri can xoa: ");
			if (scanf("%d", &value) == 1)
			{
				printf("Da xoa %d node.\n", removeValueAll(l, value));
			}
			break;
		case 9:
			printf("Gia tri can tim: ");
			if (scanf("%d", &value) == 1)
			{
				int pos = indexOf(l, value);
				if (pos == -1)
					printf("Khong tim thay.\n");
				else
					printf("Tim thay tai vi tri %d.\n", pos);
			}
			break;
		case 10:
			printf("Vi tri: ");
			if (scanf("%d", &index) == 1)
			{
				if (getValueAt(l, index, out))
					printf("Gia tri: %d\n", out);
				else
					printf("Vi tri khong hop le.\n");
			}
			break;
		case 11:
			printf("Vi tri va gia tri moi: ");
			if (scanf("%d %d", &index, &value) == 2)
			{
				if (!setAt(l, index, value))
					printf("Vi tri khong hop le.\n");
			}
			break;
		case 12:
			reverseList(l);
			printf("Da dao nguoc.\n");
			break;
		case 13:
			printf(isSymmetric(l) ? "Doi xung.\n" : "Khong doi xung.\n");
			break;
		case 14:
			printForward(l);
			break;
		case 15:
			printBackward(l);
			break;
		case 16:
			printf("Kich thuoc: %d\n", sizeOf(l));
			break;
		case 17:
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
