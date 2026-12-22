
#include <iostream>
#include <string>
using namespace std;

// 1. HAM KIEM TRA CHUOI RONG
int chuoiRong(string s) {
    for (int i = 0; i < s.length(); i++) {
        if (s[i] != ' ' && s[i] != '\t') {
            return 0;
        }
    }
    return 1;
}

// 2. HAM NHAP CHUOI
string nhapChuoi(string thongBao) {
    string s;

    do {
        cout << thongBao;
        getline(cin, s);

        if (chuoiRong(s)) {
            cout << "Du lieu khong duoc de trong!\n";
        }
    } while (chuoiRong(s));

    return s;
}

// 3. HAM NHAP SO
int nhapSo(string thongBao, int min, int max) {
    string s;
    int x, hopLe;

    while (true) {
        cout << thongBao;
        getline(cin, s);

        x = 0;
        hopLe = 1;

        if (chuoiRong(s)) {
            hopLe = 0;
        }

        for (int i = 0; i < s.length(); i++) {
            if (s[i] < '0' || s[i] > '9') {
                hopLe = 0;
                break;
            }

            int chuSo = s[i] - '0';

            if (x > (2147483647 - chuSo) / 10) {
                hopLe = 0;
                break;
            }

            x = x * 10 + chuSo;
        }

        if (hopLe && x >= min && x <= max) {
            return x;
        }

        cout << "Du lieu khong hop le! Vui long nhap lai.\n";
    }
}

// 4. CAC MANG QUAN LY DUNG CHUNG
PhongTro* dsPhong[100];
NguoiThue dsNguoi[200];
HopDongThue dsHopDong[200];
HoaDonLuu dsHoaDon[500];

int soPhong = 0;
int soNguoi = 0;
int soHopDong = 0;
int soHoaDon = 0;

// 5. DANH SACH HOA DON CHUA THANH TOAN
void danhSachPhongNo() {
    int coNo = 0;

    cout << "\n====== DANH SACH HOA DON CHUA THANH TOAN ======\n";

    for (int i = 0; i < soHoaDon; i++) {
        if (dsHoaDon[i].daThanhToan == 0) {
            coNo = 1;

            cout << "Ma phong: "
                 << dsHoaDon[i].maPhong << endl;

            cout << "Thang: "
                 << dsHoaDon[i].thang << "/"
                 << dsHoaDon[i].nam << endl;

            cout << "So tien no: "
                 << dsHoaDon[i].tongTien << " dong\n";

            cout << "----------------------------------\n";
        }
    }

    if (coNo == 0) {
        cout << "Khong co hoa don nao dang no!\n";
    }
}

// 6. THONG KE THEO THANG
void thongKeTheoThang() {
    int thang = nhapSo("Nhap thang can thong ke: ", 1, 12);
    int nam = nhapSo("Nhap nam: ", 1, 2147483647);

    long long tong = 0;
    int dem = 0;

    cout << "\n====== THONG KE THANG "
         << thang << "/" << nam << " ======\n";

    for (int i = 0; i < soHoaDon; i++) {
        if (dsHoaDon[i].thang == thang
            && dsHoaDon[i].nam == nam) {

            cout << "Phong: "
                 << dsHoaDon[i].maPhong << endl;

            cout << "Tien: "
                 << dsHoaDon[i].tongTien << " dong\n";

            tong += dsHoaDon[i].tongTien;
            dem++;
        }
    }

    if (dem == 0) {
        cout << "Khong co hoa don trong thang nay!\n";
    }
    else {
        cout << "So hoa don: " << dem << endl;
        cout << "Tong tien hoa don: " << tong << " dong\n";
    }
}

// 7. HAM MAIN
int main() {
    int luaChon;

    do {
        cout << "\n========== QUAN LY TIEN THUE NHA TRO ==========\n";
        cout << "1. Them phong tro\n";
        cout << "2. Them nguoi thue\n";
        cout << "3. Lap hop dong thue\n";
        cout << "4. Nhap dien, nuoc da su dung\n";
        cout << "5. Lap hoa don thang\n";
        cout << "6. Danh sach phong con no tien\n";
        cout << "7. Thong ke tong tien thu theo thang\n";
        cout << "0. Thoat\n";
        cout << "===============================================\n";

        luaChon = nhapSo("Nhap lua chon: ", 0, 7);

        switch (luaChon) {
        case 1:
            themPhong();
            break;

        case 2:
            themNguoiThue();
            break;

        case 3:
            lapHopDong();
            break;

        case 4:
            nhapDienNuoc();
            break;

        case 5:
            lapHoaDon();
            break;

        case 6:
            danhSachPhongNo();
            break;

        case 7:
            thongKeTheoThang();
            break;

        case 0:
            cout << "Da thoat chuong trinh!\n";
            break;
        }
    } while (luaChon != 0);

    giaiPhongBoNho();

    return 0;
}

