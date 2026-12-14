#include "hoadon.h"
#include "utils.h"
#include "vattu.h"
#include <iostream>
#include <cmath>

using namespace std;

//========== XU LY CHI TIET HOA DON ==========

nodecthd* timcthd(nodecthd* ct, const char mavt[]){
    nodecthd* p = ct;
    
    while(p != nullptr && sosanhma(p->info.mavt, mavt) != 0){
        p = p->next;
    }
    
    return p;
}

bool kiemtracthd(const cthd& ct){
    int i{0};
    
    while(i < 10 && ct.mavt[i] != '\0') i++;
    
    if(ct.mavt[i] != '\0') return false;
    if(ct.mavt[0] == '\0') return false;
    if(chuakhoangtrang(ct.mavt)) return false;
    
    if(ct.soluong <= 0) return false;
    if(!isfinite(ct.soluong)) return false;
    
    if(ct.dongia <= 0) return false;
    if(!isfinite(ct.dongia)) return false;
    
    if(ct.VAT < 0 || ct.VAT > 100) return false;
    if(!isfinite(ct.VAT)) return false;
    
    return true;
}

bool kiemtratonkho(char loai, double soluongton, double soluong){
    if(loai != 'N' && loai != 'X') return false;
    
    if(loai == 'X'){
        if(soluongton < soluong){
            return false;
        }
    }
    
    return true;
}

//========== CAC HAM HO TRO HOA DON ==========

nodehd* timhd(const dsnhanvien& dsnv, const char sohd[], nhanvien*& nv){
    nv = nullptr;
    
    if(dsnv.n < 0 || dsnv.n > 500) return nullptr;
    
    for(int i{0}; i < dsnv.n; i++){
        nodehd* p = dsnv.ds[i]->dshd;
        
        while(p != nullptr && sosanhma(p->info.sohd, sohd) != 0){
            p = p->next;
        }
        
        if(p != nullptr){
            nv = dsnv.ds[i];
            return p;
        }
    }
    
    return nullptr;
}

bool chuanhoahd(hoadon& hd){
    int i{0};
    
    while(i < 20 && hd.sohd[i] != '\0') i++;
    
    if(hd.sohd[i] != '\0') return false;
    
    chuanhoama(hd.sohd);
    
    if(!chuanhoangay(hd.ngaylaphd)) return false;
    
    if(hd.loai >= 'a' && hd.loai <= 'z')
        hd.loai -= 32;
    
    return true;
}

bool kiemtrahd(const hoadon& hd){
    int i{0};
    
    while(i < 20 && hd.sohd[i] != '\0') i++;
    
    if(hd.sohd[i] != '\0') return false;
    if(hd.sohd[0] == '\0') return false;
    if(chuakhoangtrang(hd.sohd)) return false;
    
    int ngay, thang, nam;
    
    if(!tachngay(hd.ngaylaphd, ngay, thang, nam))
        return false;
    
    if(chuakhoangtrang(hd.ngaylaphd)) return false;
    if(hd.loai != 'X' && hd.loai != 'N') return false;
    
    return true;
}

//========== LAP HOA DON ==========

nodehd* laphoadon(const dsnhanvien& dsnv, const hoadon& hd){
    hoadon temp = hd;
    
    if(!chuanhoahd(temp)){
        cout << "So hoa don hoac ngay lap hoa don khong hop le!\n";
        return nullptr;
    }
    
    if(!kiemtrahd(temp)){
        cout << "Thong tin hoa don khong hop le!\n";
        cout << "Vui long kiem tra lai so hoa don, ngay lap va loai hoa don.\n";
        return nullptr;
    }
    
    nhanvien* nv = nullptr;
    nodehd* checktrung = timhd(dsnv, temp.sohd, nv);
    
    if(checktrung != nullptr){
        cout << "So hoa don " << temp.sohd << " da ton tai!\n";
        return nullptr;
    }
    
    temp.dscthd = nullptr;
    
    nodehd* p = new nodehd{temp, nullptr, false};
    
    return p;
}

//========== THEM CHI TIET HOA DON ==========

bool themchitiet(nodehd* hd, nodevt* root, const cthd& ct){
    if(hd == nullptr){
        cout << "Hoa don khong ton tai!\n";
        return false;
    }
    
    if(hd->daghi == true){
        cout << "Khong the them vat tu vao hoa don da ghi!\n";
        return false;
    }
    
    cthd temp = ct;
    
    int i{0};
    while(i < 10 && temp.mavt[i] != '\0') i++;
    
    if(temp.mavt[i] != '\0'){
        cout << "Ma vat tu khong duoc vuot qua 10 ky tu!\n";
        return false;
    }
    
    chuanhoama(temp.mavt);
    
    if(!kiemtracthd(temp)){
        cout << "Thong tin chi tiet hoa don khong hop le!\n";
        cout << "Vui long kiem tra lai ma vat tu, so luong, don gia va VAT.\n";
        return false;
    }
    
    nodevt* p = timvattu(root, temp.mavt);
    
    if(p == nullptr){
        cout << "Vat tu " << temp.mavt << " khong ton tai trong kho!\n";
        return false;
    }
    
    nodecthd* q = timcthd(hd->info.dscthd, p->info.mavt);
    
    if(q != nullptr){
        cout << "Vat tu " << temp.mavt << " da co trong hoa don!\n";
        return false;
    }
    
    if(hd->info.loai != 'N' && hd->info.loai != 'X'){
        cout << "Loai hoa don khong hop le!\n";
        return false;
    }
    
    if(!kiemtratonkho(hd->info.loai, p->info.soluongton, temp.soluong)){
        cout << "Vat tu " << p->info.mavt << " khong du hang de xuat!\n";
        cout << "So luong yeu cau: " << temp.soluong << '\n';
        cout << "So luong ton hien tai: " << p->info.soluongton << '\n';
        return false;
    }
    
    nodecthd* n = new nodecthd{temp, nullptr};
    
    if(hd->info.dscthd == nullptr){
        hd->info.dscthd = n;
    }
    else{
        nodecthd* head = hd->info.dscthd;
        
        while(head->next != nullptr){
            head = head->next;
        }
        
        head->next = n;
    }
    
    return true;
}

//========== XOA CHI TIET HOA DON ==========

bool xoachitiet(nodehd* hd, const char mavt[]){
    if(hd == nullptr){
        cout << "Hoa don khong ton tai!\n";
        return false;
    }
    
    if(hd->daghi == true){
        cout << "Khong the xoa vat tu trong hoa don da ghi!\n";
        return false;
    }
    
    if(mavt == nullptr){
        cout << "Ma vat tu khong hop le!\n";
        return false;
    }

    char temp[11]{};
    int i{0};

    for(; i < 10 && mavt[i] != '\0'; i++){
        temp[i] = mavt[i];
    }

    if(mavt[i] != '\0'){
        cout << "Ma vat tu khong duoc vuot qua 10 ky tu!\n";
        return false;
    }

    temp[i] = '\0';

    chuanhoama(temp);
    
    if(temp[0] == '\0'){
        cout << "Ma vat tu khong duoc de trong!\n";
        return false;
    }
    
    nodecthd* p = timcthd(hd->info.dscthd, temp);
    
    if(p == nullptr){
        cout << "Vat tu " << temp << " khong co trong hoa don!\n";
        return false;
    }
    
    if(hd->info.dscthd == p){
        hd->info.dscthd = p->next;
    }
    else{
        nodecthd* q = hd->info.dscthd;
        
        while(q->next != p){
            q = q->next;
        }
        
        q->next = p->next;
    }
    
    delete p;
    
    return true;
}

//========== XAC NHAN HOA DON ==========

bool xacnhanhoadon(dsnhanvien& dsnv, nhanvien* nv, nodehd* hd, nodevt* root){
    if(hd == nullptr){
        cout << "Hoa don khong ton tai!\n";
        return false;
    }
    
    if(nv == nullptr){
        cout << "Nhan vien lap hoa don khong hop le!\n";
        return false;
    }
    
    if(hd->daghi == true){
        cout << "Hoa don nay da duoc ghi!\n";
        return false;
    }
    
    if(hd->next != nullptr){
        cout << "Trang thai hoa don khong hop le!\n";
        return false;
    }
    
    if(hd->info.dscthd == nullptr){
        cout << "Hoa don phai co it nhat mot vat tu!\n";
        return false;
    }

    if(!kiemtrahd(hd->info)){
        cout << "Thong tin hoa don khong hop le!\n";
        return false;
    }

    nhanvien* nvphu = nullptr;
    nodehd* p = timhd(dsnv, hd->info.sohd, nvphu);

    if(p != nullptr){
        cout << "So hoa don " << hd->info.sohd << " da ton tai!\n";
        return false;
    }
    
    // Buoc 1: Kiem tra toan bo chi tiet hoa don
    
    nodecthd* q = hd->info.dscthd;
    
    while(q != nullptr){
        if(!kiemtracthd(q->info)){
            cout << "Thong tin chi tiet hoa don khong hop le!\n";
            return false;
        }
        
        nodevt* vt = timvattu(root, q->info.mavt);
        
        if(vt == nullptr){
            cout << "Vat tu " << q->info.mavt << " khong ton tai trong kho!\n";
            return false;
        }
        
        if(!kiemtratonkho(hd->info.loai, vt->info.soluongton, q->info.soluong)){
            cout << "Vat tu " << vt->info.mavt << " khong du hang de xuat!\n";
            cout << "So luong yeu cau: " << q->info.soluong << '\n';
            cout << "So luong ton hien tai: " << vt->info.soluongton << '\n';
            cout << "Hoa don chua duoc ghi!\n";
            return false;
        }
        
        if(hd->info.loai == 'N'){
            if(!isfinite(vt->info.soluongton + q->info.soluong)){
                cout << "So luong ton cua vat tu " << vt->info.mavt
                     << " vuot qua gioi han cho phep!\n";
                return false;
            }
        }
        
        q = q->next;
    }
    
    // Buoc 2: Cap nhat so luong ton kho
    
    q = hd->info.dscthd;
    
    while(q != nullptr){
        nodevt* vattugoc = timvattu(root, q->info.mavt);
        
        if(hd->info.loai == 'N'){
            vattugoc->info.soluongton += q->info.soluong;
        }
        else if(hd->info.loai == 'X'){
            vattugoc->info.soluongton -= q->info.soluong;
        }
        
        q = q->next;
    }
        
    // Buoc 3: Noi vao danh sach hoa don cua nhan vien
    
    nodehd* c = nv->dshd;
    
    if(c == nullptr){
        nv->dshd = hd;
    }
    else{
        while(c->next != nullptr){
            c = c->next;
        }
        
        c->next = hd;
    }
    
    hd->daghi = true;
    
    return true;
}

//========== HUY HOA DON DANG LAP ==========

bool huyhoadon(nodehd*& hd){
    if(hd == nullptr){
        cout << "Khong co hoa don de huy!\n";
        return false;
    }
    
    if(hd->daghi == true){
        cout << "Khong the huy hoa don da ghi!\n";
        return false;
    }
    
    if(hd->next != nullptr){
        cout << "Trang thai hoa don khong hop le!\n";
        return false;
    }
    
    nodecthd* ct = hd->info.dscthd;
    
    while(ct != nullptr){
        nodecthd* p = ct;
        ct = ct->next;
        delete p;
    }
    
    delete hd;
    hd = nullptr;
    
    return true;
}

double tinhgiatricthd(const cthd& ct){
    return ct.soluong * ct.dongia * (1 + ct.VAT / 100);
}

double tinhgiatrihd(const hoadon& hd){
    nodecthd* p = hd.dscthd;
    double tong{0};

    while(p != nullptr){
        tong += tinhgiatricthd(p->info);
        p = p->next;
    }
    return tong;
}

bool inhoadon(const dsnhanvien& dsnv, const char sohd[], nodevt* root){
    if(sohd == nullptr){
        cout << "So hoa don khong hop le!\n";
        return false;
    }

    // Buoc 1: Chuan hoa so hoa don
    char temp[21]{};
    int i{0};

    for(i; i < 20 && sohd[i] != '\0'; i++){
        temp[i] = sohd[i];
    }

    if(sohd[i] != '\0'){
        cout << "So hoa don khong duoc vuot qua 20 ky tu!\n";
        return false;
    }

    temp[i] = '\0';
    chuanhoama(temp);

    if(temp[0] == '\0'){
        cout << "So hoa don khong duoc de trong!\n";
        return false;
    }

    // Buoc 2: Tim hoa don va nhan vien
    nhanvien* nv = nullptr;
    nodehd* hd = timhd(dsnv, temp, nv);

    if(hd == nullptr || nv == nullptr){
        cout << "Khong tim thay hoa don " << temp << "!\n";
        return false;
    }

    if(hd->daghi == false){
        cout << "Hoa don nay chua duoc ghi!\n";
        return false;
    }

    // Buoc 3: Kiem tra su ton tai cua cac vat tu
    nodecthd* p = hd->info.dscthd;

    while(p != nullptr){
        if(timvattu(root, p->info.mavt) == nullptr){
            cout << "Khong tim thay vat tu "
                 << p->info.mavt << " trong kho!\n";
            return false;
        }

        p = p->next;
    }

    // Buoc 4: In thong tin chung
    cout << "\n========== HOA DON ==========\n";
    cout << "So hoa don: " << hd->info.sohd << '\n';
    cout << "Ngay lap: " << hd->info.ngaylaphd << '\n';
    cout << "Ho ten nhan vien: " << nv->ho << " " << nv->ten << '\n';

    if(hd->info.loai == 'N')
        cout << "Loai hoa don: Nhap (N)\n";
    else
        cout << "Loai hoa don: Xuat (X)\n";

    // Buoc 5: In chi tiet hoa don
    cout << "\n========== CHI TIET HOA DON ==========\n";

    p = hd->info.dscthd;

    while(p != nullptr){
        nodevt* vt = timvattu(root, p->info.mavt);

        cout << "Ma vat tu: " << p->info.mavt << '\n';
        cout << "Ten vat tu: " << vt->info.tenvt << '\n';
        cout << "So luong: " << p->info.soluong << '\n';
        cout << "Don gia: " << p->info.dongia << '\n';
        cout << "VAT: " << p->info.VAT << "%\n";
        cout << "Tri gia: " << tinhgiatricthd(p->info) << '\n';
        cout << "--------------------------------------\n";

        p = p->next;
    }

    // Buoc 6: In tong tri gia hoa don
    cout << "Tong tri gia HD: "
         << tinhgiatrihd(hd->info) << '\n';

    return true;
}