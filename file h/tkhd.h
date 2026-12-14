//=========================== NHOM HAM XU LI NGAY THANG ==========================//
bool kiemtrasonguyenc(string s){
	for (int i = 0; s[i] != '\0'; i++){
		if(s[i] < '0' || s[i] > '9') return false;
	}
	return true;
}

bool namnhuanc(int nam){
	if(nam <= 0) return false;
	return ( nam % 400 == 0 || (nam % 4 == 0 && nam % 100 != 0));
}

int songaytrongthangc (int thang, int nam){
	int dsngay[12] = {
	31, 28, 31, 30, 31, 30, 
	31, 31, 30, 31, 30, 31
	};
	
	if(thang <= 0 || thang > 12 || nam <= 0) return 0;
	if(thang == 2 && namnhuanc(nam)){
		dsngay[1] = 29;
	}
	return dsngay[thang - 1];
}

bool tachchuoingayc(const string &s, string ds[]){ // tach ngay, thang, nam -> kiem tra so ki tu '/' -> kiem tra cac ki tu co phai so nguyen hay khong 
	int k = 0;
	for(int i = 0; s[i] != '\0'; i++){
		if(s[i] == '/'){
			k++;
			if(k>2) return false;
		}
		else if(s[i] == ' '){
			continue;
		}
		
		else{
			ds[k] += s[i];	
		}
	}
	
	if(k != 2) return false;
	
	for (int j = 0; j < 3; j++){
		if(!kiemtrasonguyenc(ds[j])){
			return false;
		}
	}
	return true;
}

bool chuyentimesangsoc(const string &s, int &ngay, int &thang, int &nam){ // neu tachchuoingay dung -> coi nhu ta da co mang 3 phan tu gom ngay thang 
// nam dang la string -> check so luong ki tu trong ca 3 thanh phan do -> doi thanh so ca 3 thanh phan -> kiem tra ngay thang nam co hop le ko ? 
// hop le thi gan cho ngay, thang , nam 
	string ds[3];
	if(!tachchuoingayc(s, ds)) return false;
	if(ds[0].length() > 2 || ds[1].length() > 2 || ds[2].length() != 4) return false;
	
	int n = stoi(ds[0]);
	int t = stoi(ds[1]);
	int y = stoi(ds[2]);
	
	if(!(n > 0 && n <= songaytrongthangc(t, y))) return false;
	
	ngay = n;
	thang = t;
	nam = y;
	return true;
}

bool chuanhoangayc(string &s){ // kiem tra viec tach chuoi thanh so co thanh cong k? -> neu co thi ta doi lai thanh chuoi -> chuan hoa chuoi ve dung dinh dang 
	int ngay, thang, nam;
	if(!chuyentimesangsoc(s, ngay, thang, nam)) return false;
	
	string sn = to_string(ngay);
	string st = to_string(thang);
	string sy = to_string(nam);
	
	if(sn.length() == 1){
		sn = '0' + sn;
	}

	if(st.length() == 1){
		st = '0' + st;
	}
	
	if(sy.length() < 4){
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
int sosanhngayc(const string& a, const string& b){
    int n1,t1,y1;
    int n2,t2,y2;
    
    if(!chuyentimesangsoc(a, n1, t1, y1)) return -2;
    if(!chuyentimesangsoc(b, n2, t2, y2)) return -2;
    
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

bool namtrongkhoangngayc(const string& tungay, const string& dangxet, const string& denngay){
    int a = sosanhngayc(tungay, dangxet);
    int b = sosanhngayc(dangxet, denngay);
    int c = sosanhngayc(tungay, denngay);
    
    if(a == -2 || b == -2 || c == -2) return false;
    if(c == 1) return false;
    if(a == 1) return false;
    if(b == 1) return false;
    
    return true;
}


//=========================== THONG KE HOA DON ==========================//
double timtrigiahd(nodehd *hd){
	if(hd == NULL){
		return 0; 
	}
	
	nodecthd *cthd = hd->info.dscthd;
	double trigia{};
	while(cthd != NULL){
		trigia += cthd->info.soluong * cthd->info.dongia * (100 + cthd->info.VAT)/100.0;
		cthd = cthd -> next;
	}
	return trigia;
}


void nhapngay(string &s){
 	while(true){
 		getline(cin, s);
 		if(chuanhoangayc(s)){
 			break;
 		}
		 cout << "Ngay khong hop le! Vui long nhap lai: ";
	 }
 }

void thongkehoadon(dsnhanvien x){
string tungay, denngay;

while(true){
        cout << "Nhap tu ngay: ";
       	nhapngay(tungay);

        cout << "Nhap den ngay: ";
    	nhapngay(denngay);

        if(sosanhngayc(tungay, denngay) <= 0){
            break;
        }

        cout << "Tu ngay phai nho hon den ngay! Vui long nhap lai!\n";
    }
	
	
	cout << "			BANG LIET KE CAC HOA DON TRONG KHOANG THOI GIAN					" << endl;	
	cout << "				Tu ngay: " << tungay << "  		  "; cout << "Den ngay: " << denngay<< endl;
	cout << "So HD 		Ngay lap		Loai HD		Ho ten NV lap			Tri gia hoa don" << endl;
	
	int i = 0;
	int dem = 0;
	while(i < x.n){
		nodehd *hd = x.ds[i]->dshd;
			while(hd != NULL){
				
				if(hd->info.loai == 'X' && hd->daghi == true && namtrongkhoangngayc(tungay, hd->info.ngaylaphd, denngay)){
					cout << hd->info.sohd << "	";
					cout << hd->info.ngaylaphd << "	";
					cout << hd->info.loai << "	";
					cout << x.ds[i]->ho <<" "<< x.ds[i]->ten << "	";
					cout << timtrigiahd(hd) << "	";
					dem++;
				}
				
				hd = hd->next;
			}
		i++;	
	}
	if(dem == 0){
		cout << "Khong co hoa don nao trong thoi diem nay!" << endl;
	}
}
