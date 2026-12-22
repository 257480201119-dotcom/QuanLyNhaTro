
#include <iostream>
#include <string>
using namespace std;

// 1. LOP HOA DON THANG
class HoaDonThang {
private:
    long long tongTien;
    long long tienMoiNguoi;
    long long tienDu;

public:
    HoaDonThang() {
        tongTien = 0;
        tienMoiNguoi = 0;
        tienDu = 0;
    }

    // Template Method
    void lap(KhoanThu* ds[], int soKhoan,
             long long tienDichVu, int soNguoi) {

        tongTien = 0;

        cout << "\n------ CAC KHOAN TRONG HOA DON ------\n";

        for (int i = 0; i < soKhoan; i++) {
            long long tien = ds[i]->tinhTien();
            tongTien += tien;

            cout << "Khoan thu " << i + 1
                 << ": " << tien << " dong\n";
        }

        cout << "Tien dich vu: "
             << tienDichVu << " dong\n";

        tongTien += tienDichVu;

        cout << "Tong hoa don: "
             << tongTien << " dong\n";

        if (soNguoi > 0) {
            tienMoiNguoi = tongTien / soNguoi;
            tienDu = tongTien % soNguoi;

            cout << "So nguoi trong phong: "
                 << soNguoi << endl;

            cout << "Moi nguoi tra: "
                 << tienMoiNguoi << " dong\n";

            cout << "Phan du: "
                 << tienDu << " dong\n";

            if (tienDu > 0) {
                cout << "Nguoi dau tien tra them "
                     << tienDu << " dong.\n";
            }
        }
    }

    long long getTongTien() {
        return tongTien;
    }
};

// 2. LOP LUU HOA DON
class HoaDonLuu {
public:
    string maPhong;
    int thang;
    int nam;
    long long tongTien;
    int daThanhToan;

    void khoiTao(string ma, int t, int n,
                 long long tien) {
        maPhong = ma;
        thang = t;
        nam = n;
        tongTien = tien;
        daThanhToan = 0;
    }
};

// 3. KIEM TRA HOA DON TRUNG
int kiemTraHoaDon(string maPhong, int thang, int nam) {
    for (int i = 0; i < soHoaDon; i++) {
        if (dsHoaDon[i].maPhong == maPhong
            && dsHoaDon[i].thang == thang
            && dsHoaDon[i].nam == nam) {
            return 1;
        }
    }

    return 0;
}

// 4. NHAP DIEN NUOC DA SU DUNG
void nhapDienNuoc() {
    string ma = nhapChuoi("Nhap ma phong: ");
    int p = timPhong(ma);

    if (p == -1) {
        cout << "Khong tim thay phong!\n";
        return;
    }

    if (demNguoiTrongPhong(p) == 0) {
        cout << "Phong chua co nguoi thue!\n";
        return;
    }

    int dien = nhapSo(
        "Nhap so dien da dung trong thang (kWh): ",
        0, 2147483647
    );

    int nuoc = nhapSo(
        "Nhap so nuoc da dung trong thang (m3): ",
        0, 2147483647
    );

    dsPhong[p]->setDienDaDung(dien);
    dsPhong[p]->setNuocDaDung(nuoc);

    cout << "Cap nhat dien nuoc thanh cong!\n";
}

// 5. LAP HOA DON
void lapHoaDon() {
    if (soHoaDon >= 500) {
        cout << "Danh sach hoa don da day!\n";
        return;
    }

    int thang = nhapSo("Nhap thang: ", 1, 12);
    int nam = nhapSo("Nhap nam: ", 1, 2147483647);

    cout << "\nChon cach tinh tien nuoc:";
    cout << "\n1. Tinh theo khoi nuoc";
    cout << "\n2. Tinh theo dau nguoi\n";

    int cachTinh = nhapSo("Lua chon: ", 1, 2);

    int coPhong = 0;

    for (int i = 0; i < soPhong; i++) {
        int soNguoiPhong = demNguoiTrongPhong(i);

        if (soNguoiPhong == 0) {
            continue;
        }

        coPhong = 1;

        cout << "\n================================\n";
        cout << "LAP HOA DON PHONG "
             << dsPhong[i]->getMaPhong() << endl;

        if (kiemTraHoaDon(
            dsPhong[i]->getMaPhong(), thang, nam)) {

            cout << "Phong nay da co hoa don thang "
                 << thang << "/" << nam << "!\n";
            continue;
        }

        if (soHoaDon >= 500) {
            cout << "Danh sach hoa don da day!\n";
            break;
        }

        TienPhong tienPhong(dsPhong[i]->getGiaPhong());

        TienDien tienDien(
            dsPhong[i]->getDienDaDung(), 3500
        );

        TienNuoc tienNuoc(
            dsPhong[i]->getNuocDaDung(), 12000
        );

        TienNuocTheoDauNguoi tienNuocTheoNguoi(
            soNguoiPhong, 50000
        );

        KhoanThu* dsKhoanThu[3];

        dsKhoanThu[0] = &tienPhong;
        dsKhoanThu[1] = &tienDien;

        if (cachTinh == 1) {
            dsKhoanThu[2] = &tienNuoc;
        }
        else {
            dsKhoanThu[2] = &tienNuocTheoNguoi;
        }

        // Tien dich vu
        // Rac: 30.000 dong
        // Internet: 50.000 dong
        // Gui xe: 30.000 dong / nguoi

        long long tienDichVu =
            30000 + 50000 + 30000LL * soNguoiPhong;

        HoaDonThang hoaDon;

        hoaDon.lap(
            dsKhoanThu,
            3,
            tienDichVu,
            soNguoiPhong
        );

        // Luu hoa don
        dsHoaDon[soHoaDon].khoiTao(
            dsPhong[i]->getMaPhong(),
            thang,
            nam,
            hoaDon.getTongTien()
        );

        soHoaDon++;

        // Reset dien nuoc sau khi lap hoa don
        dsPhong[i]->resetDienNuoc();

        cout << "Da luu hoa don!\n";
    }

    if (coPhong == 0) {
        cout << "Chua co phong nao co nguoi thue!\n";
    }
}

