#include<iostream>
#include <string>
#include <iomanip>
#include <conio.h>
#include <sstream>
#include <cmath>
#include <climits>
using namespace std;

//===================Danh sach CTHD===================
	struct cthd{
		char mavt[11]{};
		double soluong;
		double dongia;
		double VAT;
	};
	struct nodecthd{
		cthd info;
		nodecthd *next = NULL;
	};

		
	
//=================Danh sach hoa don==================
	struct hoadon{
		char sohd[21]{};
		string ngaylaphd;
		char loai;
		nodecthd* dscthd = NULL;
	};
	struct nodehd{
		hoadon info;
		nodehd *next = NULL;
		bool daghi = false;
	};

	

//=================Danh sach Vat tu==================
	struct vattu{
		char mavt[11]{};
		string tenvt;
		string dvt;
		double soluongton;
	};
	struct nodevt{
		vattu info;
		nodevt *pleft = NULL;
		nodevt *pright =NULL;
	};
	
	
//==================Danh sach nhan vien===============
	struct nhanvien{
		string manv;
		string ho;
		string ten;
		string phai;
		nodehd *dshd = NULL;
	};
	struct dsnhanvien{
		nhanvien *ds[500]{}; // {} ð? t? t?o d? li?u ban ð?u là null h?t thay v? d? li?u rác
		int n = 0;
	};

void khoitao(dsnhanvien& ds){
	ds.n=0;
}






































bool xacnhanthoat()
{
    char ch;
    cout << "\nBan co chac chan muon thoat? (Y/N): ";
    cout.flush();

    while(true)
    {
        ch = getch();
        if(ch == 'Y' || ch == 'y')
        {
            cout << "Y\n";
            return true;
        }
        if(ch == 'N' || ch == 'n')
        {
            cout << "N\n";
            return false;
        }
    }
} 
bool nhapDong(string &s){
    char c;
    s = "";

    while(true){
        c = getch();

        if(c == 27){
            if(xacnhanthoat()) return false;
            cout << s;
        }
        else if(c == 13){
            cout << "\n";
            return true;
        }
        else if(c == 8){
            if(s.length() > 0){
                s.erase(s.length() - 1, 1);
                cout << "\b \b";
            }
        }
        else if(c >= 32 && c <= 126){
            s += c;
            cout << c;
        }
    }
}

bool nhapDong(char s[], int n)
{
    char c;
    int i = 0;
    s[0] = '\0';

    while(true)
    {
        c = getch();

        if(c == 27)
        {
            if(xacnhanthoat())
                return false;
            else
            {
                cout << s;
                continue;
            }
        }

        else if(c == 13)
        {
            s[i] = '\0';
            cout << "\n";
            return true;
        }

        else if(c == 8)
        {
            if(i > 0)
            {
                i--;
                s[i] = '\0';
                cout << "\b \b";
            }
        }

        else if(c >= 32 && c <= 126)
        {
            if(i < n - 1)
            {
                s[i] = c;
                i++;
                s[i] = '\0';
                cout << c;
            }
        }
    }
}



void inhoa(string &s){
    for(int i = 0; i < s.length(); i++){
        if(s[i] >= 'a' && s[i] <= 'z'){
            s[i] -= 32;
        }
    }
}

void inhoa(char s[]){
    for(int i = 0; s[i] != '\0'; i++){
        if(s[i] >= 'a' && s[i] <= 'z'){
            s[i] -= 32;
        }
    }
}

void xoakhoangtrang2dau(string &s){
    int i = 0;
    int j = s.length() - 1;

    while(i <= j && laKhoangTrang(s[i])) i++;
    while(j >= i && laKhoangTrang(s[j])) j--;

    int k = 0;

    for(; i <= j; i++){
        s[k++] = s[i];
    }

    s.resize(k);
}

void xoakhoangtrang2dau(char s[]){
    int i = 0;
    int j = 0;

    while(s[j] != '\0') j++;
    j--;

    while(i <= j && laKhoangTrang(s[i])) i++;
    while(j >= i && laKhoangTrang(s[j])) j--;

    int k = 0;

    for(; i <= j; i++){
        s[k++] = s[i];
    }

    s[k] = '\0';
}
void xoaallkhoangtrang(string &s){
    int k = 0;

    for(int i = 0; i < s.length(); i++){
        if(!laKhoangTrang(s[i])){
            s[k++] = s[i];
        }
    }

    s.resize(k);
}

void xoaallkhoangtrang(char s[]){
    int k = 0;

    for(int i = 0; s[i] != '\0'; i++){
        if(!laKhoangTrang(s[i])){
            s[k++] = s[i];
        }
    }

    s[k] = '\0';
}




int kq(char s[], char t[]){
    int i = 0;
    while(s[i] != '\0' && t[i] != '\0')
    {
        if(s[i] > t[i])
            return 1;
        if(s[i] < t[i])
            return -1;
        i++;
}
    if(s[i] == '\0' && t[i] == '\0')
        return 0;
    if(s[i] == '\0')
        return -1;
    return 1;
}
int kqs(string s, string t){
    int i = 0;
    while(s[i] != '\0' && t[i] != '\0') {
        if(s[i] > t[i])
            return 1;
        if(s[i] < t[i])
            return -1;
        i++;
    }
    if(s[i] == '\0' && t[i] == '\0')
        return 0;
    if(s[i] == '\0')
        return -1;
    return 1;
}
bool kiemtrarong(string s){
    int i = 0;
    while(s[i] != '\0')
    {
        if(s[i] != ' ')
            return false;
        i++;
    }
    return true;
}
void coppy(char s[], char t[])
{
    int i = 0;
    while(t[i] != '\0')
    {
        s[i] = t[i];
        i++;
    }
    s[i] = '\0';
}
bool checktrungvt(nodevt* root,char* mavt){
	if (root==NULL)
	return false;
	if (kq(mavt,root->info.mavt)==0)
	return true;
	if (kq(mavt,root->info.mavt)==-1)
	return checktrungvt(root->pleft,mavt);
	return checktrungvt(root->pright,mavt);
}
nodevt* timvt(nodevt* root,char x[]){
	if (root==NULL)
	return NULL;
	if (kq(x,root->info.mavt)==0) return root;
		if (kq(x,root->info.mavt)==-1)
		return timvt(root->pleft,x);
		return timvt(root->pright,x);
}
nodevt * createnode(vattu x){
	nodevt * p=new nodevt;
	p->info=x;
	p->pleft=NULL;
	p->pright=NULL;
	return p;
}


bool nhap(nodevt *&root, vattu &x)
{
    string s;

    // Nhap ma vat tu
    while(true)
    {
        cout << "Nhap ma vat tu: ";
        if(!nhapDong(s)) return false;

        if(kiemtrarong(s))
        {
            cout << "Ma vat tu khong duoc de trong!\n";
            continue;
        }
        int dodai = 0;
        while(s[dodai] != '\0') dodai++;
        if(dodai > 10)
        {
            cout << "Ma vat tu toi da 10 ky tu!\n";
            continue;
        }
        inhoa(s);
        xoaallkhoangtrang(s);
        
        int i = 0;
        while(s[i] != '\0')
        {
            x.mavt[i] = s[i];
            i++;
        }
        x.mavt[i] = '\0';
        if(checktrungvt(root, x.mavt))
        {
            cout << "Ma vat tu da ton tai! Nhap lai.\n";
            continue;
        }
        break;
    }
    do
    {
        cout << "Nhap ten vat tu: ";
        if(!nhapDong(x.tenvt)) return false;
        
        inhoa(x.tenvt);
        xoakhoangtrang2dau(x.tenvt);
        
        if(kiemtrarong(x.tenvt))
            cout << "Ten vat tu khong duoc de trong!\n";
    } while(kiemtrarong(x.tenvt));
    do
    {
        cout << "Nhap don vi tinh: ";
        if(!nhapDong(x.dvt)) return false;
        
        inhoa(x.dvt);
        xoakhoangtrang2dau(x.dvt);
        
        if(kiemtrarong(x.dvt))
            cout << "Don vi tinh khong duoc de trong!\n";
    } while(kiemtrarong(x.dvt));
    while(true)
    {
        cout << "Nhap so luong ton: ";
        if(!nhapDong(s)) return false;

        if(kiemtrarong(s))
        {
            cout << "So luong ton khong duoc de trong!\n";
            continue;
        }

        bool hopLe = true;
        for(int i = 0; s[i] != '\0'; i++)
        {
            if(s[i] < '0' || s[i] > '9')
            {
                hopLe = false;
                break;
            }
        }

        if(!hopLe)
        {
            cout << "So luong ton phai la so nguyen khong am!\n";
            continue;
        }

        x.soluongton = 0;
        for(int i = 0; s[i] != '\0'; i++)
            x.soluongton = x.soluongton * 10 + (s[i] - '0');
        break;
    }

    return true;
}
void insert(nodevt*& root,vattu x){
	if (root==NULL){
		root=createnode(x);
	}
	else if(kq(x.mavt,root->info.mavt)<0)
	insert(root->pleft,x);
	else if(kq(x.mavt,root->info.mavt)>0)
	insert(root->pright,x); 
} 
void LNR(nodevt *root)
{
    if(root != NULL)
    {
        LNR(root->pleft);
        cout << left
             << setw(12) << root->info.mavt
             << setw(25) << root->info.tenvt
             << setw(15) << root->info.dvt
             << setw(15) << root->info.soluongton
             << endl;
        LNR(root->pright);
    }
}
void danhsachvattu(nodevt *root)
{
    cout << "\n\n";
    cout << "\t\t\t DANH SACH VAT TU\n\n";

    cout << left
         << setw(12) << "MA VT"
         << setw(25) << "TEN VAT TU"
         << setw(15) << "DON VI"
         << setw(15) << "SO LUONG TON" << endl;

    cout << "---------------------------------------------------------------\n";

    if(root == NULL)
        cout << "\t\tDanh sach vat tu rong!\n";
    else
        LNR(root);
}
int count(nodevt *root){
	if(root==NULL)
	return 0;
	return count(root->pleft)+count(root->pright)+1;
} 
void duavaomang(nodevt *root ,vattu a[],int &n){
	if(root==NULL)
	return;
	a[n]=root->info;
	n++;
	duavaomang(root->pleft,a,n);
	duavaomang(root->pright,a,n);
}
void sapxep(vattu a[],int n){
	for (int i=0;i<n-1;i++){
		for(int j=0;j<n-i-1;j++){
			if (kqs(a[j].tenvt,a[j+1].tenvt)>0){
				vattu t;
				t=a[j];
				a[j]=a[j+1];
				a[j+1]=t;
			}
		}
	}
	
}
void intheoten(nodevt*root){
	int i=count(root);
	if (i==0)
	{
		cout << " khong co phan tu!"<< endl;
		return ;
	}
	vattu *a=new vattu [i];
	int dem=0;
	duavaomang(root,a,dem);
	sapxep(a,dem);
	cout<<"MAVT\t TENVATU\t DONVITINH\t SOLUONGTON\n\n";
	for (int j=0;j<dem;j++){
		cout << a[j].mavt << "      ";
		cout << a[j].tenvt<< "      ";
		cout << a[j].dvt<<"        ";
		cout << a[j].soluongton<< "      ";
		cout << endl;
	}
    delete[] a;
}
void xoavattu(nodevt*&root,char * mavt){
	if (root==NULL)
	return;
	if(kq(mavt,root->info.mavt)<0)
	xoavattu(root->pleft,mavt);
	else if (kq(mavt,root->info.mavt)>0)
	xoavattu(root->pright,mavt);
	else {
		if(root->pleft==NULL&& root->pright==NULL){
		delete root;
			root=NULL;
			}
		else if(root->pleft==NULL){
			nodevt * p=root;
			root=root->pright;
			delete p;
		
		}
		else if (root->pright==NULL){
			nodevt *p=root;
			root=root->pleft;
			delete p;
		}
		else{
			nodevt *p=root->pright;
			while (p->pleft!=NULL){
				p=p->pleft;
				
			}
			root->info=p->info;
			xoavattu(root->pright,p->info.mavt);
		} 
	}
}

void hieuchinhma(nodevt*& root, char mavt[])
{
    if(root== NULL) return;
    if(kq(mavt,root->info.mavt) < 0)
        hieuchinhma(root->pleft, mavt);
    else if(kq(mavt,root->info.mavt) > 0)
        hieuchinhma(root->pright, mavt);
    else
    {
        char mamoi[11];
	cin.ignore(1000, '\n');
        do
        {
            cout << "Nhap ma vat tu moi: ";
            
            if(!nhapDong(mamoi, 11))
    return;
            chuanhoa(mamoi);
            if(mamoi[0] == '\0')
                cout << "Ma vat tu khong duoc de trong!\n";
            else if(kq(mavt, mamoi) != 0 &&
                    checktrungvt(root, mamoi)==true)
                cout << "Ma vat tu da ton tai!\n";
        } while(mamoi[0] == '\0' ||
                (kq(mavt, mamoi) != 0 &&
                 checktrungvt(root, mamoi)));
        if(kq(mavt, mamoi) == 0){
            cout << "Ma vat tu khong thay doi!";
            return;
        }
        vattu x =root->info;
        coppy(x.mavt, mamoi);
        xoavattu(root, mavt);
        insert(root, x);
        cout << "Hieu chinh ma vat tu thanh cong!";
    }
}


void hieuchinhten(nodevt* root , char mavt[]){
    if(root == NULL) return;
    if(kq(mavt,root->info.mavt) < 0)
        hieuchinhten(root->pleft, mavt);
    else if(kq(mavt,root->info.mavt) > 0)
        hieuchinhten(root->pright, mavt);
    else
    {
        cin.ignore(1000, '\n');
        do{
            cout << "Nhap ten vat tu moi: ";
                 if(!nhapDong(root->info.tenvt))
    return;
            if(root->info.tenvt[0] == '\0')
                cout << "Ten vat tu khong duoc de trong!\n";
        } while(root->info.tenvt[0] == '\0');
        cout << "Hieu chinh ten vat tu thanh cong!";
    }
}

void hieuchinhdvt(nodevt* root, char mavt[]){
    if(root == NULL) return;
   
    if(kq(mavt, root->info.mavt) < 0)
        hieuchinhdvt(root->pleft,mavt);
    else if(kq(mavt, root->info.mavt) > 0)
        hieuchinhdvt(root->pright, mavt);
    else {
        cin.ignore(1000, '\n');
        do {
            cout << "Nhap don vi tinh moi: ";
          if(!nhapDong(root->info.dvt ))
    return;
            if(kiemtrarong(root->info.dvt))
                cout << "Don vi tinh khong duoc de trong!\n";
        } while(kiemtrarong(root->info.dvt));
        cout << "Hieu chinh don vi tinh thanh cong!";
    }
}

#include"nhapnv.h"
#include"indsnv.h"
#include"tkhd.h"
#include"in10vt.h"

#include"cuongmoi.h" 

int menudong(const char* tieude, const char* ds[], int n,
             nodevt *root = NULL,
             bool hienThiVT = false,
             dsnhanvien *dsnv = NULL,
             int loaiMenu = 0)
{
    int c = 0;
    int k;

    do
    {
        system("cls");

        cout << "\n\n" << tieude << "\n";

        for(int i = 0; i < n; i++)
        {
            if(i == c)
                cout << "  >> " << ds[i] << " <<\n";
            else
                cout << "     " << ds[i] << "\n";
        }

        if(hienThiVT)
            danhsachvattu(root);

        if(loaiMenu == 1 && dsnv != NULL)
            indsnvtheoma(*dsnv);

        if(loaiMenu == 2 && dsnv != NULL)
          danhsachhoadon(*dsnv);
        cout << "\nUP/DOWN: Len/Xuong\n";
        cout << "ENTER: Chon\n";
        cout << "ESC: Quay lai menu truoc\n";

        k = getch();

        if(k == 27)
        {
            if(xacnhanthoat())
                return -1;
            else
                continue;
        }

        if(k == 0 || k == 224)
        {
            k = getch();

            if(k == 72)
            {
                c--;
                if(c < 0) c = n - 1;
            }
            else if(k == 80)
            {
                c++;
                if(c >= n) c = 0;
            }
        }

    } while(k != 13);

    return c;
}



void hieuchinh(nodevt*& root, char mavt[])
{
    if(root == NULL)
    {
        cout << "Khong tim thay vat tu!";
        return;
    }
    if(kq(mavt,root->info.mavt) < 0)
        hieuchinh(root->pleft, mavt);
    else if(kq(mavt,root->info.mavt) > 0)
        hieuchinh(root->pright, mavt);

    else
    {
        const char* ds[] = {
            "Hieu chinh ma vat tu",
            "Hieu chinh ten vat tu",
            "Hieu chinh don vi tinh",
            "Quay lai"
        };

        int chon = menudong("HIEU CHINH VAT TU", ds, 4);

        if(chon == -1)
            return;

        switch(chon)
        {
            case 0:
                hieuchinhma(root, mavt);
                break;
            case 1:
                hieuchinhten(root, mavt);
                break;
            case 2:
                hieuchinhdvt(root, mavt);
                break;

            case 3:
                return;
        }
    }
}


void hieuchinhnhanvien(dsnhanvien &x)
{
    if(x.n == 0)
    {
        cout << "Danh sach nhan vien rong!\n";
        return;
    }
string ma;
			if(!(nhapmanv_trung(x, ma, "Nhap ma nhan vien muon hieu chinh: " ))) return;
		
    const char* ds[] = {
        "Hieu chinh ma nhan vien",
        "Hieu chinh ho nhan vien",
        "Hieu chinh ten nhan vien",
        "Hieu chinh phai nhan vien",
        "Quay lai"
    };

    int chon;

    do
    {
        chon = menudong("HIEU CHINH NHAN VIEN", ds, 5);

        if(chon == -1)
            return;

        switch(chon)
        {
            case 0:
                hieuchinhmanv(x, ma );
                getch();
                break;

            case 1:
                hieuchinhhonv (x, ma);
                getch();
                break;

            case 2:
                hieuchinhtennv(x, ma);
                getch();
                break;

            case 3:
                hieuchinhphainv(x, ma);
                getch();
                break;

            case 4:
                return;
        }

    } while(true);
}
















int menutong(){
	 const	char* ds[]={
		" Quan ly vat tu",
		" Quan ly nhan vien",
		" Quan ly hoa don",
		" Thong ke",
		" Luu du lieu",
		" Doc du lieu",
		" Thoat"
	};
	return menudong("QUAN LY VAT TU",ds,7);
}
int menuvattu(nodevt *root)
{
    const char* ds[] = {
        "Them vat tu",
        "Danh sach vat tu",
        "Xoa vat tu",
        "Hieu chinh vat tu",
        "Quay lai"
    };

    return menudong("QUAN LY VAT TU", ds, 5, root, true);
}
int menunhanvien(dsnhanvien &dsnv)
{
    const char* ds[] = {
        "Them nhan vien",
        "Xoa nhan vien",
        "Hieu chinh nhan vien",
        "In danh sach nhan vien theo ten",
        "Quay lai"
    };

    return menudong("QUAN LY NHAN VIEN", ds, 5, NULL, false, &dsnv, 1);
}
int menuhoadon(dsnhanvien &dsnv)
{
    const char* ds[] = {
        "Lap hoa don",
        "Quay lai"
    };

    return menudong("QUAN LY HOA DON",
                    ds, 2, NULL, false, &dsnv, 2);
}
int menuthongke()
{
     const char* ds[] = {
        "Thong ke hoa don theo khoang ngay",
        "TOP 10 vat tu co doanh thu cao nhat",
        "Thong ke doanh thu theo thang",
        "Quay lai"
    };

    return menudong("THONG KE", ds, 4);
}
void xulyvattu(nodevt*& root)
{
    int chon;
	char ma[11]; 
    do
    {
        chon = menuvattu(root);
        if(chon == -1)
    return;
        switch(chon)
        {
            case 0:
            	{
            	vattu x;
              if(!nhap(root, x)){
              	 getch();
              	   break; 
			  }
                
              insert(root, x);
              cout << " Them vat tu thanh cong!";
              getch();
                break;
}
            case 1:
            	{
            	if(root==NULL)
            	cout<< " danh sach rong";
            	else
            intheoten(root);
            getch();
                break;
            }
            case 2:
            	  do
    {
        cout <<"\nnhap ma vat tu can xoa: ";
     if(!nhapDong(ma, 11))
    break; 
        chuanhoa(ma);
        if(ma[0] == '\0')
            cout << "Ma vat tu khong duoc de trong!\n";
    } while(ma[0] == '\0' );
              if(timvt(root,ma)!=NULL){
              	xoavattu(root,ma);
              	cout << "\nxoa vat tu thanh cong!!";
			  }
			  else cout << " khong tim thay vat tu!!!";
			  getch();
              break;
               case 3:
	{
		 do
    {
        cout << "\nNhap ma vat tu can hieu chinh: ";
      if(!nhapDong(ma, 11))
 	break; 
        chuanhoa(ma);
        if(ma[0] == '\0')
            cout << "Ma vat tu khong duoc de trong!\n";
       
    } while(ma[0] == '\0');
    if(timvt(root, ma) != NULL)
    {
        hieuchinh(root, ma);
    }
    else
    {
        cout << "\nKhong tim thay vat tu!";
    }

    getch();
    break;
}
            case 4:
                break;
        }

    } while(chon != 4);
}

void xulynhanvien(dsnhanvien &ds)
{
    int chon;

    do
    {
        chon = menunhanvien(ds);
		
        if(chon == -1)
            return;

        switch(chon)
        {
            case 0:
                // Them nhan vien
                nhapnv(ds);
                getch();
                break;

            case 1:
                xoanhanvien(ds);
                getch();
                break;
                
            case 2:
			    system("cls");
			    hieuchinhnhanvien(ds);
			    getch();
			    break;
            case 3: 
            	// In danh sach nhan vien theo ten
                system("cls");
                indsnvtheoten(ds);
                getch();
                break;
                
            case 4:
                break;
        }

    } while(chon != 4);
}
void xulyhoadon(dsnhanvien &ds,nodevt* root)
{
    int chon;

    do
    {
        chon = menuhoadon(ds);

        if(chon == -1)
            return;

        switch(chon)
        {
            case 0:
              xulylaphoadon(ds,root);
                break;
            case 1:
                break;
        }

    } while(chon != 1);
}
double tinhdoanhthu(nodecthd* p)
{
    return p->info.soluong * p->info.dongia * (1 + p->info.VAT);
}
void thongkedoanhthuthang(dsnhanvien& ds, int namcanthongke)
{
    double doanhthu[12] = {0};

    for(int i = 0; i < ds.n; i++)
    {
        nhanvien* nv = ds.ds[i];
        nodehd* p = nv->dshd;

        while(p != NULL)
        {
            if(p->info.loai == 'X' && p->daghi == true)
            {
                string ngay = p->info.ngaylaphd;

                int nam = (ngay[6] - '0') * 1000
                        + (ngay[7] - '0') * 100
                        + (ngay[8] - '0') * 10
                        + (ngay[9] - '0');

                int thang = (ngay[3] - '0') * 10
                          + (ngay[4] - '0');

                if(nam == namcanthongke && thang >= 1 && thang <= 12)
                {
                    nodecthd* q = p->info.dscthd;

                    while(q != NULL)
                    {
                        doanhthu[thang - 1] += tinhdoanhthu(q);
                        q = q->next;
                    }
                }
            }

            p = p->next;
        }
    }

    cout << "\nBANG THONG KE DOANH THU NAM "
         << namcanthongke << endl;

    cout << "THANG\tDOANH THU\n";

    for(int i = 0; i < 12; i++)
    {
        cout << i + 1 << "\t" << doanhthu[i] << endl;
    }
}
void xulythongke(dsnhanvien& ds, nodevt *root)
{
    int chon;
    char ngaydau[11];
    char ngayden[11];
    int nam;

    do
    {
        chon = menuthongke();

        if(chon == -1)
            return;

        switch(chon)
        {
            case 0:
            {
//                cout << "Nhap ngay dau (dd/mm/yyyy): ";
//                cin >> ngaydau;
//
//                cout << "Nhap ngay cuoi (dd/mm/yyyy): ";
//                cin >> ngayden;

                //khoanghd(ds, ngaydau, ngayden);
                thongkehoadon(ds);
                getch();
                break;
            }

            case 1:
            {
//                cout << "Nhap ngay dau (dd/mm/yyyy): ";
//                cin >> ngaydau;
//
//                cout << "Nhap ngay cuoi (dd/mm/yyyy): ";
//                cin >> ngayden;

                //top10doanhthu(ds, ngaydau, ngayden);
                in10vattu(ds, root);
                getch();
                break;
            }

            case 2:
            {
                cout << "Nhap nam can thong ke: ";
                cin >> nam;

                thongkedoanhthuthang(ds, nam);
                getch();
                break;
            }

            case 3:
                break;
        }

    } while(chon != 3);
}
void chuongtrinh(nodevt*&root, dsnhanvien& ds)
{
    int chon;

    do
    {
        chon = menutong();
	    if(chon == -1)
            continue;
        switch(chon)
        {
            case 0: 
                xulyvattu(root);
                break;

            case 1:
            	xulynhanvien(ds);
                break;

            case 2: 
           xulyhoadon(ds, root);
                break;

            case 3: 
            //xulythongke
            xulythongke(ds, root);
                break;

            case 4: 
                cout << "\nChuc nang luu du lieu";
                getch();
                break;

            case 5: 
                cout << "\nChuc nang doc du lieu";
                getch();
                break;

            case 6: 
                cout << "\nKet thuc chuong trinh!";
                break;
        }

    } while(chon != 6);
}

int main() {
    nodevt* root = NULL;
    dsnhanvien ds;
     khoitao(ds);
	chuongtrinh(root,ds);
    return 0;
}
