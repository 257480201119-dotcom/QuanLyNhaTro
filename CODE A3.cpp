
#include <iostream>
#include <string>
using namespace std;

// =====================================================
// 1. HAM KIEM TRA VA NHAP DU LIEU
// =====================================================

int chuoiRong(string s) {
    for (int i = 0; i < s.length(); i++) {
        if (s[i] != ' ' && s[i] != '\t') {
            return 0;
        }
    }
    return 1;
}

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

// =====================================================
// 2. LOP PHONG TRO
// =====================================================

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
//hàm thuan ao 
    void setDienDaDung(int dien) {
        dienDaDung = dien;    //ham ao 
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

// =====================================================
// 3. CAC LOP PHONG KE THUA
// =====================================================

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
// ghi de 
    string loaiPhong() {
        return "Phong khep kin";
    }
};

// =====================================================
// 4. PHONG FACTORY
// =====================================================

class PhongFactory {  //ghi de 
public:
    static PhongTro* taoPhong(int loai, string ma, int gia) {
        switch (loai) {
        case 1:
            return new PhongThuong(ma, gia);
        case 2:
            return new PhongGacLung(ma, gia);
        case 3:
            return new PhongKhepKin(ma, gia);
        }    //ghi de 

        return NULL;
    }
};

// =====================================================
// 5. LOP NGUOI THUE
// =====================================================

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

// =====================================================
// 6. LOP HOP DONG THUE
// =====================================================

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

// =====================================================
// 7. NHOM LOP KHOAN THU
// =====================================================

class KhoanThu {
public:
    virtual long long tinhTien() = 0;

    virtual ~KhoanThu() {}
};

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

class TienDien : public KhoanThu {  //ham thuan ao 
private:
    int soDien;     //ham a 
    int donGia;

public:
    TienDien(int dien, int gia) {
        soDien = dien;
        donGia = gia;
    }

    long long tinhTien() {
        return (long long)soDien * donGia;
    }
};    //ghi de 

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
};  //ghi de 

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
//ham ao 
// =====================================================
// 8. LOP HOA DON THANG
// =====================================================

class HoaDonThang {
private:
    long long tongTien;
    long long tienMoiNguoi;
    long long tienDu;

public:
    HoaDonThang() {
        tongTien = 0;
        tienMoiNguoi = 0;
        tienDu = 0;   //ghi de 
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

            cout << "So nguoi trong phong: "     //dung ham ao de tinh toan 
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

// =====================================================
// 9. LOP LUU HOA DON
// =====================================================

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

// =====================================================
// 10. CAC MANG QUAN LY
// =====================================================

PhongTro* dsPhong[100];
NguoiThue dsNguoi[200];
HopDongThue dsHopDong[200];
HoaDonLuu dsHoaDon[500];

int soPhong = 0;
int soNguoi = 0;
int soHopDong = 0;
int soHoaDon = 0;

// =====================================================
// 11. CAC HAM TIM KIEM
// =====================================================

int timPhong(string ma) {
    for (int i = 0; i < soPhong; i++) {
        if (dsPhong[i]->getMaPhong() == ma) {
            return i;
        }
    }
    return -1;
}

int timNguoi(string ma) {
    for (int i = 0; i < soNguoi; i++) {
        if (dsNguoi[i].getMaNguoi() == ma) {
            return i;
        }
    }
    return -1;
}

int demNguoiTrongPhong(int viTriPhong) {
    int dem = 0;

    for (int i = 0; i < soHopDong; i++) {
        if (dsHopDong[i].getPhong() == viTriPhong) {
            dem++;
        }
    }

    return dem;
}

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

// =====================================================
// 12. CHUC NANG 1: THEM PHONG
// =====================================================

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

    if (dsPhong[soPhong] != NULL) {
        soPhong++;
        cout << "Them phong thanh cong!\n";
    }
}

// =====================================================
// 13. CHUC NANG 2: THEM NGUOI THUE
// =====================================================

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

// =====================================================
// 14. CHUC NANG 3: LAP HOP DONG
// =====================================================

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

// =====================================================
// 15. CHUC NANG 4: NHAP DIEN NUOC DA SU DUNG
// =====================================================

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

// =====================================================
// 16. CHUC NANG 5: LAP HOA DON
// =====================================================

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

        // Kiem tra hoa don trung
        if (kiemTraHoaDon(dsPhong[i]->getMaPhong(), thang, nam)) {
            cout << "Phong nay da co hoa don thang "
                 << thang << "/" << nam << "!\n";
            continue;
        }

        if (soHoaDon >= 500) {
            cout << "Danh sach hoa don da day!\n";
            break;
        }

        // Tao cac khoan thu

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

        // Tien dich vu:
        // Rac: 30.000 dong
        // Internet: 50.000 dong
        // Gui xe: 30.000 dong / nguoi

        long long tienDichVu =
            30000 + 50000 + 30000LL * soNguoiPhong;

        // Lap hoa don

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

// =====================================================
// 17. CHUC NANG 6: DANH SACH HOA DON CHUA THANH TOAN
// =====================================================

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

// =====================================================
// 18. CHUC NANG 7: THONG KE THEO THANG
// =====================================================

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

// =====================================================
// 19. HAM HIEN THI DANH SACH PHONG
// =====================================================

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

// =====================================================
// 20. HAM GIAI PHONG BO NHO
// =====================================================

void giaiPhongBoNho() {
    for (int i = 0; i < soPhong; i++) {
        delete dsPhong[i];
        dsPhong[i] = NULL;
    }
}

// =====================================================
// 21. HAM MAIN
// =====================================================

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

