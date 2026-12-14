
//=========================== NHAP NHAN VIEN ==========================//
bool kiemtratrungnv(const dsnhanvien &x, const string &ma){
	int i = 0;
	while(i < x.n){
		if(ma == x.ds[i]->manv){
			return true;
		}
		i++;
	}
	return false;}	
		  
int timvitrichen(const dsnhanvien &x, const string &ma){
	int vt = 0;
	while(vt < x.n){
		if(ma > x.ds[vt]->manv){
			vt++;
		}
		else{
		break;}
	}
	return vt;
}		  
 

bool nhapmanv_them(const dsnhanvien &x, string &ma){
	while(true){
		
		cout <<"Nhap ma nhan vien: ";
		
    	if(!nhapDong(ma)) return false;
    
		if(kiemtrarong(ma)){
    	cout <<"Ma nhan vien khong duoc rong! Vui long nhap lai.\n";
		continue;
	}
	
	chuanhoama(ma);
	
	if(kiemtratrungnv(x, ma)) {
        cout << "Ma nhan vien da ton tai! Vui long nhap lai.\n";
    	continue;
	}
    	break;
}
	return true;
}

bool nhaphotennv(const dsnhanvien &x, string &s ,string c){
    while(true){
        cout << c;

        if(!nhapDong(s)) return false;

        if(kiemtrarong(s)){
            cout << "Khong duoc rong! Vui long nhap lai.\n";
            continue;
        }

        chuanhoa(s);
        break;
    }
	return true; 
}

bool nhapphainv(const dsnhanvien &x, string &phai){
	while(true){
	cout << "Nhap phai(NAM/NU): ";
	if(!(nhapDong(phai))) return false;
	if(kiemtrarong(phai)){
		cout << "Phai khong duoc rong! Vui long nhap lai\n";
		continue;
	}
	chuanhoama(phai);
	if(phai != "NAM" && phai != "NU"){
		cout << "Phai chi duoc la nam hoac nu!\n";
		continue;
	}
	break;
	}
	return true;
}

void nhapnv(dsnhanvien &x){
	
	if(x.n >= 500){
		cout <<"Danh sach nhan vien da day! Khong the nhap them" << endl;
		return;
	}
	
	else{
		
string ma;
	if(!(nhapmanv_them(x, ma))) return;
	
	
	
string ho, ten;
if(!(nhaphotennv(x, ho, "Nhap ho: "))) return;
if(!(nhaphotennv(x, ten, "Nhap ten: "))) return;
	
string phai;
if(!(nhapphainv(x, phai))) return;


		int vt = timvitrichen(x, ma);
			int k = x.n;
			while(k > vt){
				x.ds[k] = x.ds[k-1];
				k--;
			}
				
			x.ds[vt] = new nhanvien;
			x.ds[vt]->manv = ma;
			x.ds[vt]->ho = ho;
			x.ds[vt]->ten = ten;
			x.ds[vt]->phai = phai;
			cout << "Them nhan vien thanh cong!" << endl;
			x.n++;
			return;	
	}
}



void indsnvtheoma(dsnhanvien x){
	cout <<"\n\n";
	cout <<"\t\t DANH SACH NHAN VIEN\n\n";

	cout << left
         << setw(20) << "MA NHAN VIEN"
         << setw(15) << "HO"
         << setw(25) << "TEN NHAN VIEN"
         << setw(15) << "PHAI" << endl;

    cout << "---------------------------------------------------------------\n";
    
    if(x.n == 0){
		cout << "\t\tDanh sach nhan vien rong!\n"; 
	}
	else{
		for(int i = 0; i < x.n; i++){
    	
		cout << left
         << setw(20) << x.ds[i]->manv
         << setw(15) << x.ds[i]->ho
         << setw(25) << x.ds[i]->ten
         << setw(15) << x.ds[i]->phai
         << endl;
}
		}
	}


//=========================Xoa nhan vien=========================//
//nhap ma can xoa -> kiem tra ma co ton tai (neu ko-> bao loi va nhap lai)	neu co -> hoi ban co chac chan muon xoa khong (neu ko->return)
//
//neu co -> xoa -> return;



int timvitrinv(const dsnhanvien &x, string ma){
	for(int i = 0; i < x.n; i++){
		if(x.ds[i]->manv == ma){
			return i;
		}
	}
	return -1;
}

void xoacthd(nodecthd* &head){
    while(head != NULL){
        nodecthd *p = head;
        head = head->next;
        delete p;
    }
}

void xoahoadon(nodehd* &head){
    while(head != NULL){
        nodehd *p = head;
        head = head->next;

        xoacthd(p->info.dscthd);

        delete p;
    }
}

bool nhapmanv_trung(const dsnhanvien &x, string &ma ,string s){
    while(true){
        cout << s;

        if(!nhapDong(ma)) return false;

        if(kiemtrarong(ma)){
            cout << "Ma khong duoc rong! Vui long nhap lai.\n";
            continue;
        }

        chuanhoama(ma);

        if(!kiemtratrungnv(x, ma)){
            cout << "Ma khong ton tai! Vui long nhap lai.\n";
            continue;
        }

        cout << "Da tim thay ma!\n";
        break;
    }
    return true;
}
    


void xoanhanvien(dsnhanvien &x){
    string ma;
    if(!(nhapmanv_trung(x, ma, "Nhap ma nhan vien muon xoa: " ))) return;

    string lc;

    while(true){
        cout << "Ban co chac chan muon xoa khong? (Y/N)\n";

        if(!nhapDong(lc)) return;

        if(kiemtrarong(lc)){
            continue;
        }

        if(lc.length() != 1){
        	cout << "Chi (Y/N)\n";
            continue;
        }

        inhoa(lc);

        if(lc != "Y" && lc != "N"){
            continue;
        }

        break;
    }

    if(lc == "Y"){
        int vt = timvitrinv(x, ma);

        xoahoadon(x.ds[vt]->dshd);
		delete x.ds[vt];

        for(int i = vt; i < x.n-1; i++){
            x.ds[i] = x.ds[i+1];
        }

        x.ds[x.n] = NULL;
		x.n--;

        cout << "Da xoa nhan vien thanh cong!\n";
    }
    else{
        cout << "Da huy thao tac xoa!\n";
    }
}




//=======================HIEU CHINH NHAN VIEN===================//

bool nhapmanv_moi_hieuchinh(const dsnhanvien &x, string &ma, string macu){
    while(true){
        cout << "Nhap ma nhan vien moi: ";

        if(!nhapDong(ma)) return false;

        if(kiemtrarong(ma)){
            cout << "Ma khong duoc rong!\n";
            continue;
        }

        chuanhoama(ma);

        if(ma != macu && kiemtratrungnv(x, ma)){
            cout << "Ma da ton tai!\n";
            continue;
        }

        break;
    }
    return true;
}


	void hieuchinhmanv(dsnhanvien &x, string ma){
		string mamoi;
		if(!(nhapmanv_moi_hieuchinh(x, mamoi, "Nhap ma nhan vien moi: " ))) return;
			
			
		int vtcu = timvitrinv(x, ma);
		
		// con tro p luu dia chi cua nhanvien can hieu chinh
		nhanvien *p = x.ds[vtcu];
		p->manv = mamoi;
		
		for(int i = vtcu; i < x.n-1; i++){
			x.ds[i] = x.ds[i+1];
		}
		x.n--;
		
		int vtmoi =	timvitrichen(x, mamoi);
		int k = x.n;
			for(k; k > vtmoi; k--){
				x.ds[k] = x.ds[k-1];
			}
			
		x.ds[vtmoi] = p;
		x.n++;
			cout << "Hieu chinh ma nhan vien thanh cong!\n"; 
	}
	
	


	void hieuchinhhonv(dsnhanvien &x, string ma){
		string homoi;
		if(!(nhaphotennv(x, homoi, "Nhap ho moi: "))) return;
		
		int vt = timvitrinv(x, ma);

		x.ds[vt]->ho = homoi;
			cout << "Hieu chinh ho nhan vien thanh cong!\n"; 
		}
	
	
	
	
	void hieuchinhtennv(dsnhanvien &x, string ma){
		string tenmoi;
		if(!(nhaphotennv(x, tenmoi, "Nhap ten moi: "))) return;
		
		
		int vt = timvitrinv(x, ma);
		
		x.ds[vt]->ten = tenmoi;
			cout << "Hieu chinh ten nhan vien thanh cong!\n"; 
	}
	
	
	
	
	void hieuchinhphainv(dsnhanvien &x, string ma){
		string phaimoi;
		if(!(nhapphainv(x, phaimoi))) return;
			
		int vt = timvitrinv(x, ma);

		x.ds[vt]->phai = phaimoi;
			cout << "Hieu chinh phai nhan vien thanh cong!\n"; 
	}
	
	
