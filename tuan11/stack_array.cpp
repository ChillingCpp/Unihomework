// Stack - Dynamic Array (khong OOP, khong std::vector)
#include <stdio.h>
#include <stdlib.h>

struct Stack { int *data; int capacity; int top; };

// Function Declaration
bool initStack(Stack &s, int capacity);
void destroyStack(Stack &s);
bool isEmpty(const Stack &s);
bool isFull(const Stack &s);
int stackSize(const Stack &s);

bool growStack(Stack &s, int newCapacity);
bool push(Stack &s, int value);
bool pop(Stack &s, int &out);
bool peek(const Stack &s, int &out);

void clearStack(Stack &s);
void printStack(const Stack &s);

// Function implementation
bool initStack(Stack &s, int capacity)
{
	if (capacity < 1) capacity = 1;
	s.data = (int *)malloc(sizeof(int) * capacity);
	if (s.data == nullptr) { s.capacity = 0; s.top = -1; return false; }
	s.capacity = capacity;
	s.top = -1;
	return true;
}

void destroyStack(Stack &s)
{
	free(s.data);
	s.data = nullptr;
	s.capacity = 0;
	s.top = -1;
}

bool isEmpty(const Stack &s) { return s.top < 0; }

bool isFull(const Stack &s) { return s.data != nullptr && s.top + 1 >= s.capacity; }

int stackSize(const Stack &s) { return s.top + 1; }

// Tang suc chua, giu nguyen du lieu cu.
bool growStack(Stack &s, int newCapacity)
{
	if (newCapacity <= s.capacity) return true;
	int *p = (int *)realloc(s.data, sizeof(int) * newCapacity);
	if (p == nullptr) return false;
	s.data = p;
	s.capacity = newCapacity;
	return true;
}

bool push(Stack &s, int value)
{
	if (s.data == nullptr && !initStack(s, 1)) return false;
	if (isFull(s)) {
		int newCapacity = s.capacity > 0 ? s.capacity * 2 : 1;
		if (!growStack(s, newCapacity)) return false;
	}
	s.top++;
	s.data[s.top] = value;
	return true;
}

bool pop(Stack &s, int &out)
{
	if (isEmpty(s)) return false;
	out = s.data[s.top];
	s.top--;
	return true;
}

bool peek(const Stack &s, int &out)
{
	if (isEmpty(s)) return false;
	out = s.data[s.top];
	return true;
}

void clearStack(Stack &s) { s.top = -1; }

void printStack(const Stack &s)
{
	if (isEmpty(s)) { printf("[rong]\n"); return; }
	printf("day [");
	for (int i = 0; i <= s.top; i++) {
		printf("%d", s.data[i]);
		if (i < s.top) printf(", ");
	}
	printf("] dinh  (size = %d/%d)\n", stackSize(s), s.capacity);
}

// ---------------------------------------------------------------- main
static void printMenu()
{
	printf("\n===== STACK (DYNAMIC ARRAY) =====\n");
	printf("1. push      2. pop       3. peek\n");
	printf("4. isEmpty   5. isFull    6. size\n");
	printf("7. in        8. clear     0. thoat\n");
	printf("Chon: ");
}

int main()
{
	Stack s;
	if (!initStack(s, 4)) { printf("Khong the cap phat bo nho.\n"); return 1; }

	int choice = -1;
	while (choice != 0) {
		printMenu();
		if (scanf("%d", &choice) != 1) { printf("Du lieu nhap khong hop le.\n"); break; }

		int value = 0;
		switch (choice) {
		case 1:
			printf("Gia tri: ");
			if (scanf("%d", &value) == 1) {
				if (push(s, value)) printf("Da push %d.\n", value);
				else printf("Stack day hoac het bo nho.\n");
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
		case 4: printf(isEmpty(s) ? "Stack rong.\n" : "Stack khong rong.\n"); break;
		case 5: printf(isFull(s) ? "Stack day.\n" : "Stack chua day.\n"); break;
		case 6: printf("Size = %d, capacity = %d\n", stackSize(s), s.capacity); break;
		case 7: printStack(s); break;
		case 8: clearStack(s); printf("Da clear.\n"); break;
		case 0: break;
		default: printf("Lua chon khong hop le.\n"); break;
		}
	}

	destroyStack(s);
	printf("Ket thuc chuong trinh.\n");
	return 0;
}
