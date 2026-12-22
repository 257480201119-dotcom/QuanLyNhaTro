
#include <iostream>
#include <string>
using namespace std;

// 1. LOP PHONG TRO
class PhongTro {
protected:
    string maPhong;
    int giaPhong;
    int dienDaDung;
    int nuocDaDung;

public:
    PhongTro(string ma, int gia) {
        maPhong = ma;
        giaPhong = gia;
        dienDaDung = 0;
        nuocDaDung = 0;
    }

    virtual string loaiPhong() = 0;
    virtual ~PhongTro() {}

    string getMaPhong() {
        return maPhong;
    }

    int getGiaPhong() {
        return giaPhong;
    }

    int getDienDaDung() {
        return dienDaDung;
    }

    int getNuocDaDung() {
        return nuocDaDung;
    }

    void setDienDaDung(int dien) {
        dienDaDung = dien;
    }

    void setNuocDaDung(int nuoc) {
        nuocDaDung = nuoc;
    }

    void resetDienNuoc() {
        dienDaDung = 0;
        nuocDaDung = 0;
    }

    void hienThi() {
        cout << "Ma phong: " << maPhong << endl;
        cout << "Loai phong: " << loaiPhong() << endl;
        cout << "Gia phong: " << giaPhong << " dong\n";
        cout << "Dien da dung: " << dienDaDung << " kWh\n";
        cout << "Nuoc da dung: " << nuocDaDung << " m3\n";
    }
};

// 2. CAC LOP PHONG KE THUA
class PhongThuong : public PhongTro {
public:
    PhongThuong(string ma, int gia)
        : PhongTro(ma, gia) {}

    string loaiPhong() {
        return "Phong thuong";
    }
};

class PhongGacLung : public PhongTro {
public:
    PhongGacLung(string ma, int gia)
        : PhongTro(ma, gia) {}

    string loaiPhong() {
        return "Phong gac lung";
    }
};

class PhongKhepKin : public PhongTro {
public:
    PhongKhepKin(string ma, int gia)
        : PhongTro(ma, gia) {}

    string loaiPhong() {
        return "Phong khep kin";
    }
};

// 3. PHONG FACTORY
class PhongFactory {
public:
    static PhongTro* taoPhong(int loai, string ma, int gia) {
        switch (loai) {
        case 1:
            return new PhongThuong(ma, gia);
        case 2:
            return new PhongGacLung(ma, gia);
        case 3:
            return new PhongKhepKin(ma, gia);
        }

        return 0;
    }
};

// 4. HAM TIM PHONG
int timPhong(string ma) {
    for (int i = 0; i < soPhong; i++) {
        if (dsPhong[i]->getMaPhong() == ma) {
            return i;
        }
    }
    return -1;
}

// 5. CHUC NANG THEM PHONG
void themPhong() {
    if (soPhong >= 100) {
        cout << "Danh sach phong da day!\n";
        return;
    }

    string ma = nhapChuoi("Nhap ma phong: ");

    if (timPhong(ma) != -1) {
        cout << "Ma phong da ton tai!\n";
        return;
    }

    cout << "\n1. Phong thuong";
    cout << "\n2. Phong gac lung";
    cout << "\n3. Phong khep kin\n";

    int loai = nhapSo("Chon loai phong: ", 1, 3);
    int gia = nhapSo("Nhap gia phong: ", 1, 2147483647);

    dsPhong[soPhong] = PhongFactory::taoPhong(loai, ma, gia);

    if (dsPhong[soPhong] != 0) {
        soPhong++;
        cout << "Them phong thanh cong!\n";
    }
}

// 6. HAM HIEN THI DANH SACH PHONG
void hienThiPhong() {
    cout << "\n====== DANH SACH PHONG ======\n";

    if (soPhong == 0) {
        cout << "Chua co phong nao!\n";
        return;
    }

    for (int i = 0; i < soPhong; i++) {
        dsPhong[i]->hienThi();

        cout << "So nguoi dang thue: "
             << demNguoiTrongPhong(i) << endl;

        cout << "-------------------------\n";
    }
}

// 7. HAM GIAI PHONG BO NHO
void giaiPhongBoNho() {
    for (int i = 0; i < soPhong; i++) {
        delete dsPhong[i];
        dsPhong[i] = 0;
    }
}

