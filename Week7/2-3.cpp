#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
struct Nut23 {
    vector<int> khoa;  
    vector<Nut23*> con; 

    bool laNutLa() const { return con.empty(); }
};
struct KetQuaTach {
    bool daTach = false;
    int khoaGiua = 0;
    Nut23* nhanhTrai = nullptr;
    Nut23* nhanhPhai = nullptr;
};
class Cay23 {
public:
    Nut23* goc = nullptr;
    ~Cay23() { giaiPhong(goc); }
    bool timKiem(int giaTri) const {
        Nut23* hienTai = goc;
        while (hienTai) {
            if (find(hienTai->khoa.begin(), hienTai->khoa.end(), giaTri) != hienTai->khoa.end()) {
                return true;
            }
            if (hienTai->laNutLa()) {
                return false;
            }
            size_t viTriCon = xacDinhNhanh(hienTai, giaTri);
            hienTai = hienTai->con[viTriCon];
        }
        return false;
    }
    void them(int giaTri) {
        if (!goc) {
            goc = new Nut23();
            goc->khoa.push_back(giaTri);
            return;
        }
        KetQuaTach kq = themDeQuy(goc, giaTri);
        if (kq.daTach) {
            Nut23* gocMoi = new Nut23();
            gocMoi->khoa = {kq.khoaGiua};
            gocMoi->con = {kq.nhanhTrai, kq.nhanhPhai};
            goc = gocMoi;
        }
    }
    void duyetTangDan() const {
        duyetDeQuy(goc);
        cout << '\n';
    }
    void inTheoTang() const {
        vector<Nut23*> hangDoiTang;
        if (goc) {
            hangDoiTang.push_back(goc);
        }
        int tang = 0;
        while (!hangDoiTang.empty()) {
            cout << "Tang " << tang << ": ";
            vector<Nut23*> tangKeTiep;
            for (Nut23* nut : hangDoiTang) {
                cout << '[';
                for (size_t i = 0; i < nut->khoa.size(); i++) {
                    if (i > 0) cout << '|';
                    cout << nut->khoa[i];
                }
                cout << "]  ";
                for (Nut23* nutCon : nut->con) {
                    tangKeTiep.push_back(nutCon);
                }
            }
            cout << '\n';
            hangDoiTang = move(tangKeTiep);
            tang++;
        }
    }
private:
    static size_t xacDinhNhanh(const Nut23* nut, int giaTri) {
        size_t idx = 0;
        while (idx < nut->khoa.size() && giaTri > nut->khoa[idx]) {
            idx++;
        }
        return idx;
    }
    KetQuaTach themDeQuy(Nut23* nut, int giaTri) {
        // Không chèn khóa đã xuất hiện
        if (find(nut->khoa.begin(), nut->khoa.end(), giaTri) != nut->khoa.end()) {
            return KetQuaTach();
        }
        if (nut->laNutLa()) {
            nut->khoa.push_back(giaTri);
            sort(nut->khoa.begin(), nut->khoa.end());
        } else {
            size_t pos = xacDinhNhanh(nut, giaTri);
            KetQuaTach kqCon = themDeQuy(nut->con[pos], giaTri);
            if (!kqCon.daTach) {
                return KetQuaTach();
            }
            nut->khoa.insert(nut->khoa.begin() + pos, kqCon.khoaGiua);
            nut->con.erase(nut->con.begin() + pos);
            nut->con.insert(nut->con.begin() + pos, kqCon.nhanhPhai);
            nut->con.insert(nut->con.begin() + pos, kqCon.nhanhTrai);
        }
        if (nut->khoa.size() == 3) {
            Nut23* trai = new Nut23();
            Nut23* phai = new Nut23();
            trai->khoa = {nut->khoa[0]};
            phai->khoa = {nut->khoa[2]};
            if (!nut->laNutLa()) {
                trai->con = {nut->con[0], nut->con[1]};
                phai->con = {nut->con[2], nut->con[3]};
            }
            KetQuaTach kq;
            kq.daTach = true;
            kq.khoaGiua = nut->khoa[1];
            kq.nhanhTrai = trai;
            kq.nhanhPhai = phai;
            delete nut;
            return kq;
        }
        return KetQuaTach();
    }
    void duyetDeQuy(const Nut23* nut) const {
        if (!nut) return;
        for (size_t i = 0; i < nut->khoa.size(); i++) {
            if (!nut->laNutLa()) {
                duyetDeQuy(nut->con[i]);
            }
            cout << nut->khoa[i] << ' ';
        }
        if (!nut->laNutLa()) {
            duyetDeQuy(nut->con.back());
        }
    }
    static void giaiPhong(Nut23* nut) {
        if (!nut) return;
        for (Nut23* nutCon : nut->con) {
            giaiPhong(nutCon);
        }
        delete nut;
    }
};
int main() {
    Cay23 cay;
    vector<int> dayKhoa = {10, 20, 30, 40, 50, 60, 70, 5, 15, 25};
    for (int so : dayKhoa) {
        cay.them(so);
        cout << "\nSau khi them " << so << ":\n";
        cay.inTheoTang();
    }
    cout << "\nKet qua duyet tang dan: ";
    cay.duyetTangDan();
    cout << "Tim 40: " << cay.timKiem(40)
         << " | Tim 99: " << cay.timKiem(99) << '\n';
    return 0;
}