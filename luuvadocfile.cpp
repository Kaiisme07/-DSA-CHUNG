#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

void docfile(dsnhanvien&, nodevt*&);
void luufile(const dsnhanvien&, nodevt*);

void ghicthd(ofstream& f, const cthd& ct){
    f << ct.mavt << '\n';
    f << ct.soluong << '\n';
    f << ct.dongia << '\n';
    f << ct.VAT << '\n';
}

int demcthd(nodecthd* head){
    int dem{0};
    while(head != NULL){
        dem++;
        head = head->next;
    }
    
    return dem;
}

void ghihd(ofstream& f, const hoadon& hd){
    f << hd.sohd << '\n';
    f << hd.ngaylaphd << '\n';
    f << hd.loai << '\n';
    f << demcthd(hd.dscthd) << '\n';
    
    nodecthd* p = hd.dscthd;
    while(p != NULL){
        ghicthd(f, p->info);
        p = p->next;
    }
}

int demhd(nodehd* hd){
    int dem{0};
    while(hd != NULL){
        dem++;
        hd = hd->next;
    }
    return dem;
}

void ghidshd(ofstream& f, nodehd* head){
    int dem = demhd(head);
    f << dem << '\n';
    nodehd* p = head;
    while(p != NULL){
        ghihd(f, p->info);
        p = p->next;
    }
}

void ghinv(ofstream& f, const nhanvien& nv){
    f << nv.manv << '\n';
    f << nv.ho << '\n';
    f << nv.ten << '\n';
    f << nv.phai <<'\n';
    
    ghidshd(f, nv.dshd);
}

void ghidsnv(ofstream& f, const dsnhanvien& dsnv){
    f << dsnv.n << '\n';
    for(int i{0}; i < dsnv.n; i++){
        ghinv(f, *dsnv.ds[i]);
    }
}

void ghivattu(ofstream& f, nodevt* root){
    if(root == NULL) return;
    f << root->info.mavt << '\n';
    f << root->info.tenvt <<'\n';
    f << root->info.dvt << '\n';
    f << root->info.soluongton <<'\n';
    ghivattu(f, root->pleft);
    ghivattu(f, root->pright);
}

void luufile(const dsnhanvien& dsnv, nodevt* root){
    ofstream fvt("vattu.txt");
    ofstream fnv("nhanvien.txt");
    
    if(!fvt || !fnv){
        cout << "Khong the mo file" << '\n';
        return;
    }
    
    fvt << setprecision(17);
    fnv << setprecision(17);
    
    ghivattu(fvt,root);
    ghidsnv(fnv, dsnv);
     
    fvt.close();
    fnv.close();

    if(!fvt || !fnv){
        cout << "Luu du lieu that bai" << '\n';
        return;
    }
    
    cout << "Luu du lieu thanh cong" << '\n';
    
    return;
}

bool doccthd(ifstream& f, cthd& ct){
    if(!f.getline(ct.mavt, 11)) return false;
    if(!(f >> ct.soluong)) return false;
    if(!(f >> ct.dongia)) return false;
    if(!(f >> ct.VAT)) return false;
    f.ignore();
    
    return true;
}

bool docdscthd(ifstream& f, nodecthd*& head){
    int dem{};
    if(!(f >> dem)) return false;
    if(dem < 0) return false;
    f.ignore();
    
    nodecthd* tail = head;
    for(int i{0}; i < dem; i++){
        nodecthd* p = new nodecthd;
        if(!doccthd(f, p->info)){
            delete p;
            xoacthd(head);
            return false;
        }
        
        if(head == NULL){
            head = p;
        }
        else{
            tail->next = p;
        }
        tail = p;
    }
    return true;
}

bool dochd(ifstream& f, hoadon& hd){
    if(!f.getline(hd.sohd, 21)) return false;
    if(!getline(f, hd.ngaylaphd)) return false;
    if(!(f >> hd.loai)) return false;
    if(hd.loai != 'N' && hd.loai != 'X') return false;
    if(!docdscthd(f, hd.dscthd)) return false;
    
    return true;
}

bool docdshd(ifstream& f, nodehd*& head){
    int dem{0};
    if(!(f >> dem)) return false;
    f.ignore();
    if(dem < 0) return false;
    
    nodehd* tail = head;
    for(int i{0}; i < dem; i++){
        nodehd* p = new nodehd;
        if(!dochd(f, p->info)){
            xoacthd(p->info.dscthd);
            delete p;
            xoahoadon(head);
            return false;
        }
        p->daghi = true;
        if(head == NULL){
            head = p;
        }
        else{
            tail->next = p;
        }
        tail = p;
    }
    return true;
}

bool docnv(ifstream& f, nhanvien& nv){
    if(!getline(f, nv.manv)) return false;
    if(!getline(f, nv.ho)) return false;
    if(!getline(f, nv.ten)) return false;
    if(!getline(f, nv.phai)) return false;
    
    if(!docdshd(f,nv.dshd)) return false;
    
    return true;
}

void xoadsnv(dsnhanvien& dsnv){
    if(dsnv.n < 0) return;
    for(int i{0}; i < dsnv.n; i++){
        xoahoadon(dsnv.ds[i]->dshd);
        delete dsnv.ds[i];
        dsnv.ds[i] = NULL;
    }
    
    dsnv.n = 0;
}    

bool docdsnhanvien(ifstream& f, dsnhanvien& dsnv){
    int dem{0};
    if(!(f >> dem)) return false;
    f.ignore();
    if(dem < 0 || dem > 500) return false;
    
    for(int i{0}; i < dem; i++){
        dsnv.ds[i] = new nhanvien;
        if(!docnv(f, *dsnv.ds[i])){
            xoahoadon(dsnv.ds[i]->dshd);
            delete dsnv.ds[i];
            dsnv.ds[i] = NULL;
            xoadsnv(dsnv);
            return false;
        }
        dsnv.n++;
    }
    
    return true;
}

bool doc1vattu(ifstream& f, vattu& vt){
    if(!f.getline(vt.mavt, 11)) return false;
    if(!getline(f, vt.tenvt)) return false;
    if(!getline(f, vt.dvt)) return false;
    if(!(f >> vt.soluongton)) return false;
    f.ignore();
    
    return true;
}

bool docvattu(ifstream& f, nodevt*& root){
    while(f.peek() != EOF){
        vattu vt{};
        if(!doc1vattu(f, vt)) return false;
        
        insert(root, vt);
    }
    return f.eof() && !f.bad();
}

void xoacayvt(nodevt*& root){
    if(root == NULL) return;
    xoacayvt(root->pleft);
    xoacayvt(root->pright);
    delete root;
    root = NULL;
}

void docfile(dsnhanvien& dsnv, nodevt*& root){
    ifstream fvt("vattu.txt");
    ifstream fnv("nhanvien.txt");
    
    if(!fvt || !fnv){
        cout <<"Khong the mo file" << '\n';
        return;
    }
    
    nodevt* roottam = NULL;
    dsnhanvien dstam{};
    
    if(!docvattu(fvt, roottam)){
        xoacayvt(roottam);
        cout << "Doc vat tu that bai"<< '\n';
        return;
    }
    if(!docdsnhanvien(fnv, dstam)){
        xoacayvt(roottam);
        xoadsnv(dstam);
        cout << "Doc nhan vien that bai" << '\n';
        return;
    }
    //xoa du lieu thua cu
    xoacayvt(root);
    xoadsnv(dsnv);
    
    //lay du lieu moi
    dsnv = dstam;
    root = roottam;
    
    fvt.close();
    fnv.close();
    
    cout <<"Doc file thanh cong" << '\n';
    return;
}