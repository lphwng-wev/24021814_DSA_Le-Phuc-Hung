#include <algorithm>
#include <iostream>
#include <string>
using namespace std;
struct NutAVL {
    int giaTri;
    NutAVL* trai;
    NutAVL* phai;
    int chieuCao;
    NutAVL(int k) : giaTri(k), trai(nullptr), phai(nullptr), chieuCao(1) {}
};
int layChieuCao(const NutAVL* nut) {
    return nut ? nut->chieuCao : 0;
}
void capNhatChieuCao(NutAVL* nut) {
    if (nut) {
        nut->chieuCao = 1 + max(layChieuCao(nut->trai), layChieuCao(nut->phai));
    }
}
int heSoCanBang(const NutAVL* nut) {
    return nut ? (layChieuCao(nut->trai) - layChieuCao(nut->phai)) : 0;
}
NutAVL* xoayPhai(NutAVL* nutTren) {
    NutAVL* nutConTrai = nutTren->trai;
    nutTren->trai = nutConTrai->phai;
    nutConTrai->phai = nutTren;
    capNhatChieuCao(nutTren);
    capNhatChieuCao(nutConTrai);
    return nutConTrai; 
}
NutAVL* xoayTrai(NutAVL* nutTren) {
    NutAVL* nutConPhai = nutTren->phai;
    nutTren->phai = nutConPhai->trai;
    nutConPhai->trai = nutTren;
    capNhatChieuCao(nutTren);
    capNhatChieuCao(nutConPhai);
    return nutConPhai;
}
NutAVL* canBangLai(NutAVL* nut) {
    capNhatChieuCao(nut);
    int chenhLech = heSoCanBang(nut);
    if (chenhLech > 1) {
        if (heSoCanBang(nut->trai) < 0) {
            nut->trai = xoayTrai(nut->trai);
        }
        return xoayPhai(nut);
    }
    if (chenhLech < -1) {
        if (heSoCanBang(nut->phai) > 0) {
            nut->phai = xoayPhai(nut->phai);
        }
        return xoayTrai(nut); // Dạng Phải - Phải
    }
    return nut;
}
NutAVL* chenKhoa(NutAVL* nut, int khoa) {
    if (!nut) {
        return new NutAVL(khoa);
    }
    if (khoa < nut->giaTri) {
        nut->trai = chenKhoa(nut->trai, khoa);
    } else if (khoa > nut->giaTri) {
        nut->phai = chenKhoa(nut->phai, khoa);
    } else {
        return nut;
    }
    return canBangLai(nut);
}
NutAVL* timNutNhoNhat(NutAVL* nut) {
    while (nut && nut->trai) {
        nut = nut->trai;
    }
    return nut;
}
NutAVL* xoaKhoa(NutAVL* nut, int khoa) {
    if (!nut) {
        return nullptr;
    }
    if (khoa < nut->giaTri) {
        nut->trai = xoaKhoa(nut->trai, khoa);
    } else if (khoa > nut->giaTri) {
        nut->phai = xoaKhoa(nut->phai, khoa);
    } else {
        if (!nut->trai || !nut->phai) {
            NutAVL* conThayThe = nut->trai ? nut->trai : nut->phai;
            delete nut;
            return conThayThe;
        }
        NutAVL* nutKeNhiem = timNutNhoNhat(nut->phai);
        nut->giaTri = nutKeNhiem->giaTri;
        nut->phai = xoaKhoa(nut->phai, nutKeNhiem->giaTri);
    }
    return canBangLai(nut);
}
bool kiemTraTonTai(const NutAVL* nut, int khoa) {
    const NutAVL* conTro = nut;
    while (conTro) {
        if (khoa == conTro->giaTri) {
            return true;
        }
        conTro = (khoa < conTro->giaTri) ? conTro->trai : conTro->phai;
    }
    return false;
}
void duyetTrungTo(const NutAVL* nut) {
    if (!nut) return;
    duyetTrungTo(nut->trai);
    cout << nut->giaTri << ' ';
    duyetTrungTo(nut->phai);
}
void veCayNgang(const NutAVL* nut, int muc = 0) {
    if (!nut) return;
    veCayNgang(nut->phai, muc + 1);
    cout << string(muc * 4, ' ') << nut->giaTri << '\n';
    veCayNgang(nut->trai, muc + 1);
}
void xoaToanBoCay(NutAVL* nut) {
    if (!nut) return;
    xoaToanBoCay(nut->trai);
    xoaToanBoCay(nut->phai);
    delete nut;
}
int main() {
    NutAVL* nutGoc = nullptr;
    int duLieuMau[] = {10, 20, 30, 40, 50, 25};
    for (int so : duLieuMau) {
        nutGoc = chenKhoa(nutGoc, so);
    }
    cout << "Cay AVL sau khi chen 10,20,30,40,50,25:\n";
    veCayNgang(nutGoc);
    cout << "Duyet trung to: ";
    duyetTrungTo(nutGoc);
    cout << "\nChieu cao cay: " << layChieuCao(nutGoc) << '\n';
    cout << "Tim 30: " << kiemTraTonTai(nutGoc, 30)
         << " | Tim 99: " << kiemTraTonTai(nutGoc, 99) << '\n';
    nutGoc = xoaKhoa(nutGoc, 40);
    cout << "\nSau khi xoa 40:\n";
    veCayNgang(nutGoc);
    cout << "Duyet trung to: ";
    duyetTrungTo(nutGoc);
    cout << '\n';
    xoaToanBoCay(nutGoc);
    return 0;
}