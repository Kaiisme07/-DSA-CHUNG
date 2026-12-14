//=========================== IN DANH SACH NHAN VIEN ==========================//
bool sosanhhoten(string t1, string t2, string h1, string h2){
	if(t1 != t2){
		return t1 < t2;
	}
	
	else{
		return h1 < h2;
	}
}

void Merge(nhanvien *ds[], int l, int m, int r){
	nhanvien *tmp[500]{};
	int k = 0;
	int i = l;
	int j = m+1;
		while(i <= m && j <= r){
			if(sosanhhoten(ds[i]->ten, ds[j]->ten, ds[i]->ho, ds[j]->ho)){
				tmp[k] = ds[i];
				i++; k++;
			}
			else{
				tmp[k] = ds[j];
				j++; k++;
			}	
		}	
		
		while(i <= m){
			tmp[k] = ds[i];
			i++; k++;
		}
		
		while(j <= r){
			tmp[k] = ds[j];
			j++; k++;
		}
	int z = 0;
	for (l; l <= r; l++){
		ds[l] = tmp[z];
		z++;
	}
}


void MergeSort(nhanvien *ds[], int l, int r){
	if(l >= r){ return;
	}
	
	int m = (l+r)/2;
	MergeSort(ds, l, m);
	MergeSort(ds, m+1, r);
	
	Merge(ds, l, m, r);
}

void indsnvtheoten(dsnhanvien x){
	if(x.n == 0){
		cout << "Danh sach rong!" << endl; 
		return;
	}	
	
	MergeSort(x.ds, 0, x.n-1);
	
	indsnvtheoma(x);
}
