//========================IN 10 VAT TU CO DOANH THU CAO NHAT TRONG 1 KHOANG THOI GIAN======================//
int sosanhchar(char a[], char b[]){
	int i = 0;
	while(a[i] == b[i] && a[i] != '\0' && b[i] != '\0'){
		i++;
	}
	if(a[i] == b[i]) return 0;
	else if(a[i] > b[i]) return 1;
	else 
		return -1;
}struct thongkevt{
	char ma[11];
	double doanhthu;	
};

bool trungmavtmangthongke(thongkevt dstk[], int dem, char ma[]){
	for (int i = 0; i < dem; i++){
		if(sosanhchar(ma, dstk[i].ma) == 0){
			return true;
		}
	}
	return false;
}

void merge(thongkevt dstk[], int l, int m, int r){
	thongkevt *tmp = new thongkevt[r - l + 1];
	int k = 0;
	int i = l;
	int j = m+1;
		while(i <= m && j <= r){
			if(dstk[i].doanhthu > dstk[j].doanhthu){
				tmp[k] = dstk[i];
				k++; i++;
			}
			else{
				tmp[k] = dstk[j];
				k++; j++;
			}
		}
		
		while(i <= m){
			tmp[k] = dstk[i];
				k++; i++;
		}
		
		while(j <= r){
			tmp[k] = dstk[j];
				k++; j++;
		}
		
		int z = 0;
		for(l; l <= r; l++){
			dstk[l] = tmp[z];
			z++;
		}
		
		delete[] tmp;
}

void mergesort(thongkevt dstk[], int l, int r){
	if( l >= r ) return;
	int m = (l+r)/2;
	mergesort(dstk, l, m);
	mergesort(dstk, m+1, r);
	merge(dstk, l, m, r);
}


void in10vattu(const dsnhanvien &x, nodevt *root){
	int n = count(root); // ham count cua Du
	if(n == 0){
		cout << "Danh sach vat tu rong!" << endl;
		return;
	}
	
	thongkevt *dstk = new thongkevt[n];
	int dem = 0;
	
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
    
    int i = 0;
    while (i < x.n){
    	nodehd *hd = x.ds[i]->dshd;
    	while(hd != NULL){
    		if(hd->info.loai == 'X' && hd->daghi == true && namtrongkhoangngayc(tungay, hd->info.ngaylaphd, denngay)){
    			nodecthd *cthd = hd->info.dscthd;
    			while(cthd != NULL){
    				if(trungmavtmangthongke(dstk, dem, cthd->info.mavt)){
    					for(int j = 0; j < dem; j++){
    						if(sosanhchar(dstk[j].ma, cthd->info.mavt) == 0){
    							dstk[j].doanhthu += cthd->info.soluong * cthd->info.dongia * (100 + cthd->info.VAT)/100.0;
							}
						}
					}
    				else{
						coppy(dstk[dem].ma, cthd->info.mavt); // ham coppy cua Du
						
						dstk[dem].doanhthu = cthd->info.soluong * cthd->info.dongia * (100 + cthd->info.VAT)/100.0;
						dem++;
					}
    				cthd = cthd -> next;
				}
			}
    		hd = hd->next;
		}
    	i++;
	}
	
	
	if(dem == 0){
    cout << "Khong co vat tu nao co doanh thu trong khoang nay!" << endl;
    delete[] dstk;
    return;
}
	
	// sap xep mang
	int l = 0;
	int r = dem-1;
	mergesort(dstk, l, r);
	// in mang
    for(int j = 0; j < dem && j < 10; j++){
		nodevt* p = timvt(root, dstk[j].ma); // ham timvt cua Du

   		if(p != NULL){
        	cout << p->info.tenvt <<" "<< dstk[j].doanhthu<< endl;
    	}
	}

	//giai phong 
	delete[] dstk;
}
