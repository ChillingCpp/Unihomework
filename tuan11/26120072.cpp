#include <stdio.h>
#include <stdlib.h>
// nhap so luong phan tu
// nhap tung node
// xuat phan so
// nhap 1 phan so de them vao cuoi danh sach
// nhap vi tri va them / xoa phan so
/// huy day phan so

struct Phanso{
    int t,m;
};
struct Node{
    Phanso val;
    Node* next;
};
struct List{
    int n;
    Node *head, *tail;
};
void addhead(List &l, Phanso& val);
void addTail(List &l, Phanso& val);

Node* find(List& l, int id);
void print(List &l);
void insert(List &l, int id, Phanso& val); // insert at pos id, after id - 1
void rem(List &l, int id); // remove pos id, after id - 1
void kill(List &l);


void addhead(List &l, Phanso& val)
{
    Node* cur = (Node*) malloc(sizeof(Node));
    if (!cur) return;
    if (!l.head) {
        l.head = cur;
        l.tail = cur;
        return;
    }
    cur->val = val;
    cur->next = l.head;
    l.head = cur;
    l.n++;
}
void addTail(List &l, Phanso& val)
{
    Node* cur = (Node*) malloc(sizeof(Node));
    if (!cur) return;
    if (!l.head) {
        l.head = cur;
        l.tail = cur;
        return;
    }
    l.tail->next = cur;
    l.tail = cur;
    l.n++;
}
void print(List &l){
    for (Node* p = l.head; p; p = p->next)
        printf("%d / %d\n", p->val.t, p->val.m);
}
void insert(List& l, int id, Phanso& val){
    if (id < 0 || id > l.n) return;
    if (id == 0){
        addhead(l, val);
        return;
    }
    if (id == l.n){
        addTail(l, val);
        return;
    }
    Node* p = find(l, id-1);
    Node* cur = (Node*) malloc(sizeof(Node));
    cur->val = val;
    cur->next = p->next;
    p->next = cur;
}
void rem(List& l, int id){
    if (id < 0 || id >= l.n) return;
    if (id == 0){
        Node* tmp = l.head;
        l.head = tmp->next;
        free(tmp);
        tmp = nullptr;
        return;
    }
    Node* p = find(l, id-1);
    free(p->next);
    p->next = nullptr;
}
void kill(List& l)
{
    for (Node* prev = l.head, *cur = l.head->next; cur; prev = cur, cur = cur->next)
    {
        free(prev);
        prev = nullptr;
    }
}
int main(){
    List l{0, nullptr, nullptr};

    int n = 0;
    printf("nhap so luong phan so muon nhap");
    scanf("%d", &n);
    for (int i= 0; i < n; ++i){
        printf("nhap phan so thu %d ", n);
        Phanso v;
        scanf("%d%d", &v.t, &v.m);
        addTail(l, v);
    }

    printf("in day phan so");
    print(l);
    
    printf("nhap mot phan so de chen cuoi hang");
    Phanso v;
    scanf("%d%d", &v.t, &v.m);
    addhead(l, v);
    print(l);

    printf("nhap vi tri de chen phan so da nhap truoc do");
    int i;
    scanf("%d", &i);
    insert(l, i, v);
    print(l);

    printf("nhap vi tri de xoa mot phan so");
    scanf("%d", &i);
    rem(l, i);
    print(l);

    printf("huy danh sach phan so, ket thuc chuong trinh");
    kill(l);

}
