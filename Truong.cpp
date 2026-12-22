
#include <iostream>
#include <string>
using namespace std;

// 1. LOP NGUOI THUE
class NguoiThue {
private:
    string maNguoi;
    string hoTen;
    string soDienThoai;

public:
    void nhap(string ma) {
        maNguoi = ma;
        hoTen = nhapChuoi("Nhap ho ten: ");
        soDienThoai = nhapChuoi("Nhap so dien thoai: ");
    }

    string getMaNguoi() {
        return maNguoi;
    }

    string getHoTen() {
        return hoTen;
    }

    void hienThi() {
        cout << "Ma nguoi thue: " << maNguoi << endl;
        cout << "Ho ten: " << hoTen << endl;
        cout << "So dien thoai: " << soDienThoai << endl;
    }
};

// 2. LOP HOP DONG THUE
class HopDongThue {
private:
    string maHopDong;
    int viTriPhong;
    int viTriNguoi;

public:
    void khoiTao(string ma, int phong, int nguoi) {
        maHopDong = ma;
        viTriPhong = phong;
        viTriNguoi = nguoi;
    }

    int getPhong() {
        return viTriPhong;
    }

    int getNguoi() {
        return viTriNguoi;
    }

    string getMaHopDong() {
        return maHopDong;
    }
};

// 3. HAM TIM NGUOI THUE
int timNguoi(string ma) {
    for (int i = 0; i < soNguoi; i++) {
        if (dsNguoi[i].getMaNguoi() == ma) {
            return i;
        }
    }
    return -1;
}

// 4. DEM SO NGUOI TRONG PHONG
int demNguoiTrongPhong(int viTriPhong) {
    int dem = 0;

    for (int i = 0; i < soHopDong; i++) {
        if (dsHopDong[i].getPhong() == viTriPhong) {
            dem++;
        }
    }

    return dem;
}

// 5. THEM NGUOI THUE
void themNguoiThue() {
    if (soNguoi >= 200) {
        cout << "Danh sach nguoi thue da day!\n";
        return;
    }

    string ma = nhapChuoi("Nhap ma nguoi thue: ");

    if (timNguoi(ma) != -1) {
        cout << "Ma nguoi thue da ton tai!\n";
        return;
    }

    dsNguoi[soNguoi].nhap(ma);
    soNguoi++;

    cout << "Them nguoi thue thanh cong!\n";
}

// 6. LAP HOP DONG
void lapHopDong() {
    if (soHopDong >= 200) {
        cout << "Danh sach hop dong da day!\n";
        return;
    }

    string maHopDong = nhapChuoi("Nhap ma hop dong: ");

    string maPhong = nhapChuoi("Nhap ma phong: ");
    int p = timPhong(maPhong);

    if (p == -1) {
        cout << "Khong tim thay phong!\n";
        return;
    }

    string maNguoi = nhapChuoi("Nhap ma nguoi thue: ");
    int n = timNguoi(maNguoi);

    if (n == -1) {
        cout << "Khong tim thay nguoi thue!\n";
        return;
    }

    for (int i = 0; i < soHopDong; i++) {
        if (dsHopDong[i].getMaHopDong() == maHopDong) {
            cout << "Ma hop dong da ton tai!\n";
            return;
        }

        if (dsHopDong[i].getNguoi() == n) {
            cout << "Nguoi nay da co hop dong!\n";
            return;
        }
    }

    // Khong gioi han so nguoi trong phong
    dsHopDong[soHopDong].khoiTao(maHopDong, p, n);
    soHopDong++;

    cout << "Lap hop dong thanh cong!\n";
}

