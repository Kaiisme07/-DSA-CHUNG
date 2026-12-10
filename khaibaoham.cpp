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
		nhanvien *ds[500]{}; // {} d? t? t?o d? li?u ban d?u là null h?t thay vì d? li?u rác
		int n = 0;
	};
