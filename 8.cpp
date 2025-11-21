#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    char ma[20];
    char ten[50];
    float giaNhap;
    float giaBan;
    int soLuong;
} SanPham;

SanPham ds[MAX];
int soLuongSP = 0;
float doanhThu = 0;

// Tìm sản phẩm theo mã
int timSanPham(char ma[]) {
    for (int i = 0; i < soLuongSP; i++) {
        if (strcmp(ds[i].ma, ma) == 0)
            return i;
    }
    return -1;
}

// Nhập sản phẩm mới
void nhapSanPham() {
    int n;
    printf("Nhap so luong san pham: ");
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        char ma[20];
        printf("Ma san pham: ");
        scanf("%s", ma);
        int index = timSanPham(ma);
        if (index != -1) {
            int sl;
            printf("San pham da ton tai. Nhap so luong them: ");
            scanf("%d", &sl);
            ds[index].soLuong += sl;
            doanhThu -= sl * ds[index].giaNhap;
        } else {
            strcpy(ds[soLuongSP].ma, ma);
            printf("Ten san pham: ");
            scanf(" %[^\n]", ds[soLuongSP].ten);
            printf("Gia nhap: ");
            scanf("%f", &ds[soLuongSP].giaNhap);
            printf("Gia ban: ");
            scanf("%f", &ds[soLuongSP].giaBan);
            printf("So luong: ");
            scanf("%d", &ds[soLuongSP].soLuong);
            doanhThu -= ds[soLuongSP].giaNhap * ds[soLuongSP].soLuong;
            soLuongSP++;
        }
    }
}

// Hiển thị danh sách sản phẩm
void hienThi() {
    printf("\n%-10s %-20s %-10s %-10s %-10s\n", "Ma", "Ten", "GiaNhap", "GiaBan", "SoLuong");
    for (int i = 0; i < soLuongSP; i++) {
        printf("%-10s %-20s %-10.2f %-10.2f %-10d\n",
               ds[i].ma, ds[i].ten, ds[i].giaNhap, ds[i].giaBan, ds[i].soLuong);
    }
}

// Cập nhật thông tin sản phẩm
void capNhat() {
    char ma[20];
    printf("Nhap ma san pham can cap nhat: ");
    scanf("%s", ma);
    int index = timSanPham(ma);
    if (index != -1) {
        printf("Ten moi: ");
        scanf(" %[^\n]", ds[index].ten);
        printf("Gia nhap moi: ");
        scanf("%f", &ds[index].giaNhap);
        printf("Gia ban moi: ");
        scanf("%f", &ds[index].giaBan);
    } else {
        printf("Khong tim thay san pham!\n");
    }
}

// Sắp xếp theo giá bán
void sapXep() {
    char kieu[10];
    printf("Sap xep theo gia (tang/giam): ");
    scanf("%s", kieu);
    for (int i = 0; i < soLuongSP - 1; i++) {
        for (int j = i + 1; j < soLuongSP; j++) {
            int doi = 0;
            if (strcmp(kieu, "tang") == 0 && ds[i].giaBan > ds[j].giaBan)
                doi = 1;
            else if (strcmp(kieu, "giam") == 0 && ds[i].giaBan < ds[j].giaBan)
                doi = 1;
            if (doi) {
                SanPham temp = ds[i];
                ds[i] = ds[j];
                ds[j] = temp;
            }
        }
    }
    printf("Da sap xep xong.\n");
}

// Tìm kiếm sản phẩm
void timKiem() {
    char ma[20];
    printf("Nhap ma san pham can tim: ");
    scanf("%s", ma);
    int index = timSanPham(ma);
    if (index != -1) {
        printf("Tim thay: %s - %s - Gia ban: %.2f - SL: %d\n",
               ds[index].ma, ds[index].ten, ds[index].giaBan, ds[index].soLuong);
    } else {
        printf("Khong tim thay san pham!\n");
    }
}

// Bán sản phẩm
void banSanPham() {
    char ma[20];
    int sl;
    printf("Nhap ma san pham can ban: ");
    scanf("%s", ma);
    int index = timSanPham(ma);
    if (index != -1) {
        printf("Nhap so luong can ban: ");
        scanf("%d", &sl);
        if (ds[index].soLuong == 0) {
            printf("Het hang!\n");
        } else if (sl > ds[index].soLuong) {
            printf("Khong du hang!\n");
        } else {
            ds[index].soLuong -= sl;
            doanhThu += sl * ds[index].giaBan;
            printf("Ban thanh cong!\n");
        }
    } else {
        printf("Khong tim thay san pham!\n");
    }
}

// Hiển thị doanh thu
void hienThiDoanhThu() {
    printf("Doanh thu hien tai: %.2f\n", doanhThu);
}

// Menu chính
int main() {
    int chon;
    do {
        printf("\n--- MENU ---\n");
        printf("1. Nhap san pham\n");
        printf("2. Hien thi danh sach\n");
        printf("3. Nhap them san pham\n");
        printf("4. Cap nhat thong tin\n");
        printf("5. Sap xep theo gia\n");
        printf("6. Tim kiem san pham\n");
        printf("7. Ban san pham\n");
        printf("8. Doanh thu hien tai\n");
        printf("9. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &chon);

        switch (chon) {
            case 1: nhapSanPham(); break;
            case 2: hienThi(); break;
            case 3: nhapSanPham(); break;
            case 4: capNhat(); break;
            case 5: sapXep(); break;
            case 6: timKiem(); break;
            case 7: banSanPham(); break;
            case 8: hienThiDoanhThu(); break;
            case 9: printf("Tam biet!\n"); break;
            default: printf("Lua chon khong hop le!\n");
        }
    } while (chon != 9);

    return 0;
}