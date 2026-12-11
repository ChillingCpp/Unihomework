#include <stdio.h>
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

void print(List &l);
void insert(List &l, int id); // insert at pos id, after id - 1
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
void print(List &l)
{
    for (int i = 0, Node* p = l.head; i < n; p = p->next, ++i)
        printf("%d %d", p->val.t, p->val.m);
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

    printf("in day phan so")
    print(l);
    
    printf("nhap mot phan so de chen cuoi hang");
    Phanso v;
    scanf("%d%d", &v.t, &v.m);
    addhead(l, v);
    print(l);

    printf("nhap vi tri de chen phan so truoc do")
    int i;
    scanf("%d", &i);
    insert(l, i);
    print(l);

    printf("nhap vi tri de xoa phan so");
    scanf("%d", &i);
    remove(l, i);
    print(l);

    printf("huy phan so");
    kill(l);

}
