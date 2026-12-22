
#include <iostream>
using namespace std;

// 1. LOP KHOAN THU TRUU TUONG
class KhoanThu {
public:
    virtual long long tinhTien() = 0;

    virtual ~KhoanThu() {}
};

// 2. LOP TIEN PHONG
class TienPhong : public KhoanThu {
private:
    int gia;

public:
    TienPhong(int g) {
        gia = g;
    }

    long long tinhTien() {
        return gia;
    }
};

// 3. LOP TIEN DIEN
class TienDien : public KhoanThu {
private:
    int soDien;
    int donGia;

public:
    TienDien(int dien, int gia) {
        soDien = dien;
        donGia = gia;
    }

    long long tinhTien() {
        return (long long)soDien * donGia;
    }
};

// 4. LOP TIEN NUOC
class TienNuoc : public KhoanThu {
protected:
    int soNuoc;
    int donGia;

public:
    TienNuoc(int nuoc, int gia) {
        soNuoc = nuoc;
        donGia = gia;
    }

    virtual long long tinhTien() {
        return (long long)soNuoc * donGia;
    }
};

// 5. LOP TIEN NUOC THEO DAU NGUOI
class TienNuocTheoDauNguoi : public TienNuoc {
private:
    int soNguoi;

public:
    TienNuocTheoDauNguoi(int so, int gia)
        : TienNuoc(0, gia) {
        soNguoi = so;
    }

    long long tinhTien() {
        return (long long)soNguoi * donGia;
    }
};

