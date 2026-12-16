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
    Node *head, *tail;
};
bool addhead(List &l, Phanso& val);
bool addTail(List &l, Phanso& val);

Node* find(List& l, int id);
void print(List &l);
bool insert(List &l, int id, Phanso& val); // insert at pos id, after id - 1
bool rem(List &l, int id); // remove pos id, after id - 1
void kill(List &l);
void inpP(Phanso& v);
void inpI(int &v, bool sz = false);

void inpP(Phanso& v){
    int c = scanf("%d%d", &v.t, &v.m);
    while (c != EOF && (c < 2 || v.m == 0)){
        for (int d = getchar(); d != EOF && d != '\n'; d = getchar()) ;
        printf("\nnhap lai phan so ( mau so khac 0 ) : ");
        c = scanf("%d%d", &v.t, &v.m);
    }
    for (int d = getchar(); d != EOF && d != '\n'; d = getchar()) ;
}
void inpI(int &v, bool sz = false)
{
    int c = scanf("%d", &v);
    while (c != EOF && (c < 1 || (sz && v <= 0))){
        for (int d = getchar(); d != EOF && d != '\n'; d = getchar()) ;
        printf("\nnhap lai gia tri : ");
        c = scanf("%d", &v);
    }
    for (int d = getchar(); d != EOF && d != '\n'; d = getchar()) ;
}
bool addhead(List &l, Phanso& val)
{
    Node* cur = (Node*) malloc(sizeof(Node));
    if (!cur) return false;
    cur->val = val;
    cur->next = nullptr;
    if (!l.head) {
        l.head = cur;
        l.tail = cur;
        return true;
    }
    cur->next = l.head;
    l.head = cur;
    return true;
}
bool addTail(List &l, Phanso& val)
{
    Node* cur = (Node*) malloc(sizeof(Node));
    if (!cur) return false;
    cur->val = val;
    cur->next = nullptr;
    if (!l.head) {
        l.head = cur;
        l.tail = cur;
        return true;
    }
    l.tail->next = cur;
    l.tail = cur;
    return true;
}
Node *find(List& l,int id){
    for (Node* p = l.head; p; p= p->next, id--) if (id == 0) return p;
    return nullptr;
}
void print(List &l){
    if (!l.head) 
    {
        printf("danh sach rong\n");
        return;
    }
    for (Node* p = l.head; p; p = p->next)
        printf("%d / %d\n", p->val.t, p->val.m);
}
bool insert(List& l, int id, Phanso& val){
    if (id <= 0)
        return addhead(l, val);
    Node* p = find(l, id-1);
    if (!p || p == l.tail)
        return addTail(l, val);
    
    Node* cur = (Node*) malloc(sizeof(Node));
    if (!cur) return false;
    cur->val = val;
    cur->next = p->next;
    p->next = cur;
    return true;
}
bool rem(List& l, int id){
    if (id < 0) return false;
    if (id == 0){
        if (!l.head) return false;
        if (l.head == l.tail){
            free(l.head);
            l.head = l.tail = nullptr;
            return true;
        }
        Node* tmp = l.head;
        l.head = tmp->next;
        free(tmp);
        tmp = nullptr;
        return true;
    }
    Node* p = find(l, id-1);
    if (!p) return false;
    Node* tmp = p->next;
    if (!tmp) return false;
    if (!tmp->next) l.tail = p;
    p->next = tmp->next;
    free(tmp);
    tmp = nullptr;
    return true;
}
void kill(List& l)
{
    if (!l.head) return;
    for (Node* prev = l.head, *cur = l.head->next; 1; prev = cur, cur = cur->next)
    {
        free(prev);
        prev = nullptr;
        if (!cur) {
             l.head = l.tail = nullptr;
             return;
        }
    }
   
}
int main(){
    List l{nullptr, nullptr};

    int n = 0;
    printf("nhap so luong phan so muon nhap : ");
    inpI(n, true);
    for (int i= 0; i < n; ++i){
        printf("nhap phan so thu %d (tu so va mau so cach nhau mot khoang trang, mau so khac 0) : ", i+1);
        Phanso v;
        inpP(v);
        if (!addTail(l, v))
            printf("chen phan so that bai\n");
    }

    printf("in day phan so\n");
    print(l);
    
    printf("nhap mot phan so de chen cuoi hang : ");
    Phanso v;
    inpP(v);
    if (addTail(l, v))
        printf("chen cuoi hang thanh cong phan so\n");
    else 
        printf("chen cuoi hang phan so that bai\n");
    print(l);

    printf("nhap vi tri de chen phan so duoc them truoc do : ");
    int i;
    inpI(i);
    if (insert(l, i, v)) 
        printf("chen thanh cong phan so\n");
    else 
        printf("chen phan so that bai\n");
    print(l);

    printf("nhap vi tri de xoa phan so : ");
    inpI(i);
    if (rem(l, i)) 
        printf("xoa thanh cong phan so\n");
    else 
        printf("xoa phan so that bai\n");
    print(l);

    printf("huy danh sach phan so\n");
    kill(l);
    return 0;
}
