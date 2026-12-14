#pragma once
#include <string>

// ===== KIEM TRA KY TU =====

bool lachuso(char);

// ===== KIEM TRA VA CHUYEN DOI SO =====

bool ronghoactoankhoangtrang(const std::string&);
bool kiemtrasonguyen(const std::string&);

int chuyenthanhso(const std::string&);
bool chuyenthanhdouble(const std::string&, double&);

// ===== XU LY MA VA CHUOI =====

int sosanhma(const char[], const char[]);

bool chuakhoangtrang(const char[]);
bool chuakhoangtrang(const std::string&);


// ===== XU LY NGAY THANG =====

bool namnhuan(int);
int songaytrongthang(int, int);

bool tachchuoingay(const std::string&, std::string[]);
bool chuyentimesangso(const std::string&, int&, int&, int&);
bool chuanhoangay(std::string&);

int sosanhngay(const std::string&, const std::string&);

bool namtrongkhoangngay(
    const std::string& tungay,
    const std::string& dangxet,
    const std::string& denngay
);

#include <climits>
#include <sstream>
#include <cmath>
using namespace std;

bool lachuso(char c){
    if(c >= '0' && c <= '9') return true;
    
    return false;
}





bool ronghoactoankhoangtrang(const string& s){
    for(char c: s){
        if(!lakhoangtrang(c))
            return false;
    }
    return true;
}

bool kiemtrasonguyen(const string& s){
    if(s.empty()) return false;
    for(char c: s)
        if(!lachuso(c)) return false;
    return true;
}



int chuyenthanhso(const string& s){
    if(!kiemtrasonguyen(s)) return -1;
    
    int so = 0;
    
    for(char c: s){
        int d = c - '0';
        if(so > (INT_MAX - d)/ 10) return -1;
        so = so * 10 + d;
    }
    return so;
}

bool chuyenthanhdouble(const string& s, double& x){
    istringstream ss(s);
    
    double temp;
    if(!(ss >> temp)) return false;
    char c;
    if(ss >> c) return false;
    if(!isfinite(temp)) return false;
    x = temp;
    return true;
}





int sosanhma(const char a[], const char b[]){
    for(int i = 0; ; i++){
        if(a[i] < b[i]) return -1;
        if(a[i] > b[i]) return 1;
        
        if(a[i] == '\0') return 0;
    }
}


bool chuakhoangtrang(const char s[]){
    for(int i = 0; s[i] != '\0'; i++){
        if(lakhoangtrang(s[i])) return true;
    }
    return false;
}

bool chuakhoangtrang(const string& s){
    for(char c: s){
        if(lakhoangtrang(c)) return true;
    }
    return false;
}


// ===== NHOM HAM XU LY NGAY THANG =====

bool namnhuan(int nam){
    if(nam <= 0) return false;
    if( (nam % 400 == 0) || ((nam % 4 == 0) && (nam % 100 != 0)) ){
        return true;
    }
    return false;
}

int songaytrongthang(int thang, int nam){
    int dsngay[12] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };
    if(thang <= 0 || thang > 12 || nam <= 0) return 0;
    if(thang == 2 && namnhuan(nam)){
        dsngay[1] = 29;
    }
    return dsngay[thang - 1];
}

//tao mang, phan biet ngay, thang, nam , xoa khoang cach 2 dau
bool tachchuoingay(const string& s, string ds[]){
    int k = 0;
    for(char c: s){
        if(c == '/'){
            k++;
            if(k > 2) return false;
        }
        else{
            ds[k] += c;
        }
    }
    
    if(k != 2) return false;
    
    for(int i = 0; i < 3; i++){
        xoatoanbokhoangtrang(ds[i]);
        if(!kiemtrasonguyen(ds[i])) return false;
    }
    return true;
}

//chuyen ngay thang nam thanh so
bool chuyentimesangso(const string& s, int& ngay, int& thang, int& nam){
    string ds[3];
    if(!tachchuoingay(s,ds)) return false;
    if(ds[0].length() > 2 || ds[1].length() > 2 || ds[2].length() != 4) return false;
    
    int n = chuyenthanhso(ds[0]);
    int t = chuyenthanhso(ds[1]);
    int y = chuyenthanhso(ds[2]);
    
    if(!(n > 0 && n <= songaytrongthang(t,y))) return false;
    
    ngay = n;
    thang = t;
    nam = y;
    return true;
}

bool chuanhoangay(string& s){
    int ngay, thang, nam;
    if(!chuyentimesangso(s, ngay, thang, nam)) return false;
    
    string sn = to_string(ngay);
    string st = to_string(thang);
    string sy = to_string(nam);
    
    if(sn.length() == 1){
        sn = '0' + sn;
    }
    if(st.length() == 1){
        st = '0' + st;
    }
    while(sy.length() < 4){
        sy = '0' + sy;
    }
    s = sn + '/' + st + '/' + sy;
    return true;
}

/*
 * -1: A TRUOC B
 * 0 : A = B;
 * 1 : A SAU B
 * -2: ERROR
 */
int sosanhngay(const string& a, const string& b){
    int n1,t1,y1;
    int n2,t2,y2;
    
    if(!chuyentimesangso(a, n1, t1, y1)) return -2;
    if(!chuyentimesangso(b, n2, t2, y2)) return -2;
    
    if(y1 < y2) return -1;
    else if(y1 > y2) return 1;
    else{
        if(t1 < t2) return -1;
        else if(t1 > t2) return 1;
        else{
            if(n1 < n2) return -1;
            else if(n1 > n2) return 1;
            else return 0;
        }
    }
    return -2;
}

bool namtrongkhoangngay(const string& tungay, const string& dangxet, const string& denngay){
    int a = sosanhngay(tungay, dangxet);
    int b = sosanhngay(dangxet, denngay);
    int c = sosanhngay(tungay, denngay);
    
    if(a == -2 || b == -2 || c == -2) return false;
    if(c == 1) return false;
    if(a == 1) return false;
    if(b == 1) return false;
    
    return true;
}
nodevt* timvattu(nodevt*, const char []);
nodevt* timvattu(nodevt* root, const char mavt[]){
    nodevt* p = root;
    while(p != NULL && sosanhma(p->info.mavt, mavt) != 0){
        if(sosanhma(p->info.mavt, mavt) == 1){
            p = p->pleft;
        }
        else if(sosanhma(p->info.mavt, mavt) == -1){
            p = p->pright;
        }
    }
    return p;
}

#pragma once

//========== HAM HO TRO CHI TIET HOA DON ==========

nodecthd* timcthd(nodecthd*, const char[]);
bool kiemtracthd(const cthd&);
bool kiemtratonkho(char, double, double);

//========== HAM HO TRO HOA DON ==========

nodehd* timhd(const dsnhanvien&, const char[], nhanvien*&);
bool chuanhoahd(hoadon&);
bool kiemtrahd(const hoadon&);

//========== CAC CHUC NANG LAP HOA DON ==========

nodehd* laphoadon(const dsnhanvien&, const hoadon&);
bool themchitiet(nodehd*, nodevt*, const cthd&);
bool xoachitiet(nodehd*, const char[]);
bool xacnhanhoadon(dsnhanvien&, nhanvien*, nodehd*, nodevt*);
bool huyhoadon(nodehd*&);

// ====== TINH TIEN ======
//========== IN HOA DON ==========

double tinhgiatricthd(const cthd&);
double tinhgiatrihd(const hoadon&);
bool inhoadon(const dsnhanvien&, const char[], nodevt*);
#include <iostream>
#include <cmath>

using namespace std;

//========== XU LY CHI TIET HOA DON ==========

nodecthd* timcthd(nodecthd* ct, const char mavt[]){
    nodecthd* p = ct;
    
    while(p != NULL && sosanhma(p->info.mavt, mavt) != 0){
        p = p->next;
    }
    
    return p;
}

bool kiemtracthd(const cthd& ct){
    int i = 0;
    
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
    nv = NULL;
    
    if(dsnv.n < 0 || dsnv.n > 500) return NULL;
    
    for(int i = 0; i < dsnv.n; i++){
        nodehd* p = dsnv.ds[i]->dshd;
        
        while(p != NULL && sosanhma(p->info.sohd, sohd) != 0){
            p = p->next;
        }
        
        if(p != NULL){
            nv = dsnv.ds[i];
            return p;
        }
    }
    
    return NULL;
}

bool chuanhoahd(hoadon& hd){
    int i = 0;
    
    while(i < 20 && hd.sohd[i] != '\0') i++;
    
    if(hd.sohd[i] != '\0') return false;
    
    chuanhoama(hd.sohd);
    
    if(!chuanhoangay(hd.ngaylaphd)) return false;
    
    if(hd.loai >= 'a' && hd.loai <= 'z')
        hd.loai -= 32;
    
    return true;
}

bool kiemtrahd(const hoadon& hd){
    int i = 0;
    
    while(i < 20 && hd.sohd[i] != '\0') i++;
    
    if(hd.sohd[i] != '\0') return false;
    if(hd.sohd[0] == '\0') return false;
    if(chuakhoangtrang(hd.sohd)) return false;
    
    int ngay, thang, nam;
    
    if(!chuyentimesangso(hd.ngaylaphd, ngay, thang, nam))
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
        return NULL;
    }
    
    if(!kiemtrahd(temp)){
        cout << "Thong tin hoa don khong hop le!\n";
        cout << "Vui long kiem tra lai so hoa don, ngay lap va loai hoa don.\n";
        return NULL;
    }
    
    nhanvien* nv = NULL;
    nodehd* checktrung = timhd(dsnv, temp.sohd, nv);
    
    if(checktrung != NULL){
        cout << "So hoa don " << temp.sohd << " da ton tai!\n";
        return NULL;
    }
    
    temp.dscthd = NULL;
    
    nodehd* p = new nodehd;
    p->info = temp;
    p->next = NULL;
    p->daghi = false;
    
    return p;
}

//========== THEM CHI TIET HOA DON ==========

bool themchitiet(nodehd* hd, nodevt* root, const cthd& ct){
    if(hd == NULL){
        cout << "Hoa don khong ton tai!\n";
        return false;
    }
    
    if(hd->daghi == true){
        cout << "Khong the them vat tu vao hoa don da ghi!\n";
        return false;
    }
    
    cthd temp = ct;
    
    int i = 0;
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
    
    if(p == NULL){
        cout << "Vat tu " << temp.mavt << " khong ton tai trong kho!\n";
        return false;
    }
    
    nodecthd* q = timcthd(hd->info.dscthd, p->info.mavt);
    
    if(q != NULL){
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
    
    nodecthd* n = new nodecthd;
    n->info = temp;
    n->next = NULL;
    
    if(hd->info.dscthd == NULL){
        hd->info.dscthd = n;
    }
    else{
        nodecthd* head = hd->info.dscthd;
        
        while(head->next != NULL){
            head = head->next;
        }
        
        head->next = n;
    }
    
    return true;
}

//========== XOA CHI TIET HOA DON ==========

bool xoachitiet(nodehd* hd, const char mavt[]){
    if(hd == NULL){
        cout << "Hoa don khong ton tai!\n";
        return false;
    }
    
    if(hd->daghi == true){
        cout << "Khong the xoa vat tu trong hoa don da ghi!\n";
        return false;
    }
    
    if(mavt == NULL){
        cout << "Ma vat tu khong hop le!\n";
        return false;
    }

    char temp[11] = {0};
    int i = 0;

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
    
    if(p == NULL){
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
    if(hd == NULL){
        cout << "Hoa don khong ton tai!\n";
        return false;
    }
    
    if(nv == NULL){
        cout << "Nhan vien lap hoa don khong hop le!\n";
        return false;
    }
    
    if(hd->daghi == true){
        cout << "Hoa don nay da duoc ghi!\n";
        return false;
    }
    
    if(hd->next != NULL){
        cout << "Trang thai hoa don khong hop le!\n";
        return false;
    }
    
    if(hd->info.dscthd == NULL){
        cout << "Hoa don phai co it nhat mot vat tu!\n";
        return false;
    }

    if(!kiemtrahd(hd->info)){
        cout << "Thong tin hoa don khong hop le!\n";
        return false;
    }

    nhanvien* nvphu = NULL;
    nodehd* p = timhd(dsnv, hd->info.sohd, nvphu);

    if(p != NULL){
        cout << "So hoa don " << hd->info.sohd << " da ton tai!\n";
        return false;
    }
    
    // Buoc 1: Kiem tra toan bo chi tiet hoa don
    
    nodecthd* q = hd->info.dscthd;
    
    while(q != NULL){
        if(!kiemtracthd(q->info)){
            cout << "Thong tin chi tiet hoa don khong hop le!\n";
            return false;
        }
        
        nodevt* vt = timvattu(root, q->info.mavt);
        
        if(vt == NULL){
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
    
    while(q != NULL){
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
    
    if(c == NULL){
        nv->dshd = hd;
    }
    else{
        while(c->next != NULL){
            c = c->next;
        }
        
        c->next = hd;
    }
    
    hd->daghi = true;
    
    return true;
}

//========== HUY HOA DON DANG LAP ==========

bool huyhoadon(nodehd*& hd){
    if(hd == NULL){
        cout << "Khong co hoa don de huy!\n";
        return false;
    }
    
    if(hd->daghi == true){
        cout << "Khong the huy hoa don da ghi!\n";
        return false;
    }
    
    if(hd->next != NULL){
        cout << "Trang thai hoa don khong hop le!\n";
        return false;
    }
    
    nodecthd* ct = hd->info.dscthd;
    
    while(ct != NULL){
        nodecthd* p = ct;
        ct = ct->next;
        delete p;
    }
    
    delete hd;
    hd = NULL;
    
    return true;
}

double tinhgiatricthd(const cthd& ct){
    return ct.soluong * ct.dongia * (1 + ct.VAT / 100);
}

double tinhgiatrihd(const hoadon& hd){
    nodecthd* p = hd.dscthd;
    double tong = 0;

    while(p != NULL){
        tong += tinhgiatricthd(p->info);
        p = p->next;
    }
    return tong;
}

bool inhoadon(const dsnhanvien& dsnv, const char sohd[], nodevt* root){
    if(sohd == NULL){
        cout << "So hoa don khong hop le!\n";
        return false;
    }

    // Buoc 1: Chuan hoa so hoa don
    char temp[21] = {0};
    int i = 0;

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
    nhanvien* nv = NULL;
    nodehd* hd = timhd(dsnv, temp, nv);

    if(hd == NULL || nv == NULL){
        cout << "Khong tim thay hoa don " << temp << "!\n";
        return false;
    }

    if(hd->daghi == false){
        cout << "Hoa don nay chua duoc ghi!\n";
        return false;
    }

    // Buoc 3: Kiem tra su ton tai cua cac vat tu
    nodecthd* p = hd->info.dscthd;

    while(p != NULL){
        if(timvattu(root, p->info.mavt) == NULL){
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

    while(p != NULL){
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

void xulylaphoadon(dsnhanvien& ds, nodevt* root){
    system("cls");

    if(ds.n == 0){
        cout << "Danh sach nhan vien rong!";
        getch();
        return;
    }

    hoadon h = hoadon();
    string s;
    nhanvien* nv = NULL;

    // NHAP SO HOA DON
    while(true){
        cout << "Nhap so hoa don: ";
        if(!nhapDong(s)) return;

        chuanhoama(s);

        if(s.empty() || s.length() > 20){
            cout << "So hoa don khong hop le!\n";
            continue;
        }

        // Neu hoa don da ton tai thi cho phep in
        if(timhd(ds, s.c_str(), nv) != NULL){
            cout << "Hoa don da ton tai. In hoa don (Y/N)? ";

            string chon;
            if(!nhapDong(chon)) return;

            inhoa(chon);

            if(chon == "Y"){
                inhoadon(ds, s.c_str(), root);
                getch();
                return;
            }

            continue;
        }

        int i = 0;
        for(; i < s.length(); i++)
            h.sohd[i] = s[i];

        h.sohd[i] = '\0';
        break;
    }

    if(root == NULL){
        cout << "Danh sach vat tu rong!";
        getch();
        return;
    }

    // NHAP MA NHAN VIEN
    nv = NULL;

    while(nv == NULL){
        cout << "Nhap ma nhan vien: ";
        if(!nhapDong(s)) return;

        chuanhoama(s);

        for(int i = 0; i < ds.n; i++){
            if(ds.ds[i] != NULL && ds.ds[i]->manv == s){
                nv = ds.ds[i];
                break;
            }
        }

        if(nv == NULL)
            cout << "Nhan vien khong ton tai!\n";
    }

    // NHAP NGAY LAP
    while(true){
        cout << "Nhap ngay lap (dd/mm/yyyy): ";

        if(!nhapDong(h.ngaylaphd)) return;

        if(chuanhoangay(h.ngaylaphd)) break;

        cout << "Ngay lap khong hop le!\n";
    }

    // NHAP LOAI HOA DON
    while(true){
        cout << "Nhap loai hoa don (N/X): ";
        if(!nhapDong(s)) return;

        xoakhoangtrang2dau(s);
        inhoa(s);

        if(s == "N" || s == "X"){
            h.loai = s[0];
            break;
        }

        cout << "Loai hoa don khong hop le!\n";
    }

    // TAO HOA DON
    nodehd* hd = laphoadon(ds, h);

    if(hd == NULL){
        getch();
        return;
    }

    // XU LY CHI TIET HOA DON
    const char* menu[] = {
    "Them vat tu",
    "Xoa vat tu",
    "Xac nhan hoa don",
    "Huy hoa don"
};
    while(true){

        cout << "\n========== HOA DON "
             << hd->info.sohd << " ==========\n";

        // HIEN THI VAT TU DA THEM
        nodecthd* p = hd->info.dscthd;

        while(p != NULL){
            cout << p->info.mavt
                 << " | So luong: " << p->info.soluong
                 << " | Don gia: " << p->info.dongia
                 << " | VAT: " << p->info.VAT << "%"
                 << " | Tri gia: " << tinhgiatricthd(p->info)
                 << '\n';

            p = p->next;
        }

        cout << "Tong tri gia: "
             << tinhgiatrihd(hd->info) << '\n';
             int chon = menudong("QUAN LY CHI TIET HOA DON", menu, 4);


 switch(chon){

    case 0:{
        cthd ct = cthd();

        cout << "Nhap ma vat tu: ";
        if(!nhapDong(s)) break;

        chuanhoama(s);

        if(s.empty() || s.length() > 10){
            cout << "Ma vat tu khong hop le!\n";
            break;
        }

        int i = 0;
        for(; i < s.length(); i++)
            ct.mavt[i] = s[i];

        ct.mavt[i] = '\0';

        cout << "Nhap so luong: ";
        if(!nhapDong(s)) break;

        if(!chuyenthanhdouble(s, ct.soluong)){
            cout << "So luong khong hop le!\n";
            break;
        }

        cout << "Nhap don gia: ";
        if(!nhapDong(s)) break;

        if(!chuyenthanhdouble(s, ct.dongia)){
            cout << "Don gia khong hop le!\n";
            break;
        }

        cout << "Nhap VAT (%): ";
        if(!nhapDong(s)) break;

        if(!chuyenthanhdouble(s, ct.VAT)){
            cout << "VAT khong hop le!\n";
            break;
        }

        if(themchitiet(hd, root, ct))
            cout << "Them vat tu thanh cong!\n";

        break;
    }

    case 1:{
        cout << "Nhap ma vat tu can xoa: ";
        if(!nhapDong(s)) break;

        chuanhoama(s);

        if(xoachitiet(hd, s.c_str()))
            cout << "Xoa vat tu thanh cong!\n";

        break;
    }

    case 2:{
        if(xacnhanhoadon(ds, nv, hd, root)){
            cout << "Ghi hoa don thanh cong!\n";

            inhoadon(ds, hd->info.sohd, root);

            hd = NULL;

            getch();
            return;
        }

        break;
    }

    case 3:{
        huyhoadon(hd);
        cout << "Huy hoa don thanh cong!\n";
        getch();
        return;
    }

    case -1:{
        huyhoadon(hd);
        return;
    }
}
}	
}




void danhsachhoadon(const dsnhanvien& dsnv){
    cout << "\n\n\t\t DANH SACH HOA DON\n\n";

    cout << left
         << setw(22) << "SO HOA DON"
         << setw(15) << "NGAY LAP"
         << setw(30) << "HO TEN NHAN VIEN"
         << setw(10) << "LOAI"
         << setw(20) << "TRI GIA" << '\n';

    cout << "------------------------------------------------------------"
         << "-------------------------------------\n";

    bool cohoadon = false;

    for(int i = 0; i < dsnv.n; i++){
        nhanvien* nv = dsnv.ds[i];
        nodehd* p = nv->dshd;

        while(p != NULL){
            if(p->daghi == true){
                cout << left
                     << setw(22) << p->info.sohd
                     << setw(15) << p->info.ngaylaphd
                     << setw(30) << nv->ho + " " + nv->ten
                     << setw(10) << p->info.loai
                     << setw(20) << tinhgiatrihd(p->info)
                     << '\n';

                cohoadon = true;
            }

            p = p->next;
        }
    }

    if(!cohoadon){
        cout << "\t\tDanh sach hoa don rong!\n";
    }
}
