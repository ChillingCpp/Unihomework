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

bool allocc(Phanso *&a, int n);
bool reallocc(Phanso *&a, int n);
void freee(Phanso *&a);
bool nhapmang(Phanso *&a, int &n);
void xuatmang(Phanso *&a, int n);
bool append(Phanso *&a, int &n, Phanso &b);
bool remove(Phanso *&a, int &n);
void xoaBoDem();
bool nhapPhanSo(Phanso &p);

bool allocc(Phanso *&a, int n){
    if (n <= 0){
        printf("Loi: so luong phan so phai lon hon 0.\n");
        return false;
    }
    if ((size_t)n > (size_t)-1 / sizeof(Phanso)){
        printf("Loi: so luong phan so qua lon.\n");
        return false;
    }
    Phanso *tmp = (Phanso *) malloc(sizeof(Phanso) * (size_t)n);
    if (!tmp){
        perror("khong the cap phat");
        return false;
    }
    a = tmp;
    return true;
}
bool reallocc(Phanso *&a, int n){
    if (n <= 0){
        printf("Loi: so luong phan so phai lon hon 0.\n");
        return false;
    }
    if ((size_t)n > (size_t)-1 / sizeof(Phanso)){
        printf("Loi: so luong phan so qua lon.\n");
        return false;
    }
    Phanso *tmp = (Phanso *) realloc(a, sizeof(Phanso) * (size_t)n);
    if (!tmp){
        perror("khong the cap phat");
        return false;
    }
    a = tmp;
    return true;
}

void xoaBoDem(){
    int c;
    while ((c = getchar()) != '\n' && c != EOF){ }
}

bool nhapPhanSo(Phanso &p){
    int t, m;
    while (1){
        printf("Nhap tu so va mau so (cach nhau boi khoang trang): ");
        int soLuongDoc = scanf("%d%d", &t, &m);
        if (soLuongDoc == EOF){
            printf("\nKhong con du lieu de nhap.\n");
            return false;
        }
        if (soLuongDoc != 2){
            printf("Loi: tu so va mau so phai la so nguyen. Vui long nhap lai.\n");
            xoaBoDem();
            continue;
        }
        xoaBoDem();
        if (m == 0){
            printf("Loi: mau so phai khac 0. Vui long nhap lai.\n");
            continue;
        }
        p.t = t;
        p.m = m;
        return true;
    }
}

bool nhapmang(Phanso *&a, int &n){
    int soLuong;
    while (1){
        printf("nhap so luong phan so muon nhap : ");
        int soLuongDoc = scanf("%d", &soLuong);
        if (soLuongDoc == EOF){
            printf("\nKhong con du lieu de nhap.\n");
            return false;
        }
        if (soLuongDoc != 1){
            printf("Loi: so luong phai la so nguyen. Vui long nhap lai.\n");
            xoaBoDem();
            continue;
        }
        xoaBoDem();
        if (soLuong <= 0){
            printf("Loi: so luong phan so phai lon hon 0. Vui long nhap lai.\n");
            continue;
        }
        break;
    }

    if (!allocc(a, soLuong)) return false;
    for (int i = 0; i < soLuong; ++i){
        printf("Phan so thu %d:\n", i + 1);
        if (!nhapPhanSo(a[i])){
            freee(a);
            return false;
        }
    }
    n = soLuong;
    return true;
}
void xuatmang(Phanso *&a, int n){
    if (a == nullptr || n <= 0){
        printf("(mang rong)\n");
        return;
    }
    for (int i = 0; i < n; ++i)
        printf("%d / %d\n", a[i].t, a[i].m);
}
bool append(Phanso *&a, int &n, Phanso &b){
    if (n < 0 || (a == nullptr && n > 0)){
        printf("Loi: trang thai mang khong hop le.\n");
        return false;
    }
    printf("nhap mot phan so moi de chen vao cuoi hang :\n");
    if (!nhapPhanSo(b)) return false;
    if (!reallocc(a, n + 1)) return false;
    a[n] = b;
    n = n + 1;
    return true;
}
bool remove(Phanso *&a, int &n){
    if (a == nullptr || n <= 0){
        printf("Loi: mang rong, khong the xoa.\n");
        return false;
    }
    if (n == 1){
        free(a);
        a = nullptr;
        n = 0;
        return true;
    }
    if (!reallocc(a, n - 1)) return false;
    n = n - 1;
    return true;
}
void freee(Phanso *&a){
    if (a != nullptr){
        free(a);
        a = nullptr;
    }
}
int main(){
    Phanso *a = nullptr;
    int n = 0;

    if (!nhapmang(a, n)){
        printf("Khong the nhap mang phan so. Ket thuc chuong trinh.\n");
        freee(a);
        return 1;
    }

    printf("mang phan so moi nhap la :\n");
    xuatmang(a, n);
    
    Phanso b;
    if (append(a, n, b)){
        printf("mang phan so sau khi chen 1 phan tu vao cuoi hang la :\n");
        xuatmang(a, n);
    }
    else printf("Khong the chen phan so vao cuoi hang.\n");
    
    if (remove(a, n)){
        printf("mang phan so sau khi xoa 1 phan tu vao cuoi hang la :\n");
        xuatmang(a, n);
    }
    else printf("Khong the xoa phan so o cuoi hang.\n");

    freee(a);
    printf("huy mang phan so, ket thuc chuong trinh\n");
    return 0;
}
