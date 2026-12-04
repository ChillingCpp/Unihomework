#include <stdio.h>
#include <stdlib.h>

// nhap mang phan so : alloc
// xuat mang phan so
/// nhap mot phan so moi de chen phan so vao cuoi mang : realloc
/// xoa phan so cuoi mang : realloc
/// huy mang phan so : free


struct Phanso
{
    int t, m;
};

void allocc(Phanso *&a, int n);
void reallocc(Phanso *&a, int n);
void freee(Phanso *&a);
void nhapmang(Phanso *&a, int n);
void xuatmang(Phanso *&a, int n);
void append(Phanso *&a, int n, Phanso &b);
void remove(Phanso *&a, int n);

void allocc(Phanso *&a, int n){
    a = (Phanso *) malloc(sizeof(Phanso) * n);
    if (!a){
        free(a);
    a = nullptr;
        perror("khong the cap phat");
        return;
    }
}
void reallocc(Phanso *&a, int n){
    a = (Phanso *) realloc(a, n * sizeof(Phanso));
    if (!a){
        free(a);
    a = nullptr;
        perror("khong the cap phat");
        return;
    }
}
void nhapmang(Phanso *&a, int n){

    scanf("%d", &n);
    allocc(a, n);
    for (int i= 0; i < n; ++i) 
        {
            int x,y;
            scanf("%d%d", x, y);
            a[i] = {x, y};
        }
}
void xuatmang(Phanso *&a, int n){

    for (int i= 0; i < n; ++i) 
        printf("%d / %d\n", a[i].t, a[i].m);   
}
void append(Phanso *&a, int n, Phanso &b){
    scanf("%d%d", &b.t, b.m);
    int m = n + 1;
    reallocc(a, m);
    if (a) a[n] = b;
}
void remove(Phanso *&a, int n){
    if (n == 0) return;
    int m = n - 1;
    reallocc(a, m);
}
void freee(Phanso *&a){
    free(a);
    a = nullptr;
}
int main(){
    Phanso *a = nullptr;
    int n = 0;
    printf("nhap so luong phan so muon nhap : ");
    nhapmang(a, n);

    printf("mang phan so moi nhap la : ");
    xuatmang(a, n);
    
    Phanso b;
    printf("nhap mot phan so moi de chen vao cuoi hang : ");
    append(a, n, b);
    printf("mang phan so sau khi chen 1 phan tu vao cuoi hang la : ");
    xuatmang(a, n);
    
    remove(a, n);
    printf("mang phan so sau khi xoa 1 phan tu vao cuoi hang la : ");
    xuatmang(a, n);

    freee(a);
    printf("huy mang phan so, ket thuc chuong trinh");
    return 0;
}
