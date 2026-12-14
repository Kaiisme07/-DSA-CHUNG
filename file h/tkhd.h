//=========================== THONG KE HOA DON ==========================//

double timtrigiahd(nodehd *hd)
{
    if(hd == NULL) return 0;

    nodecthd *cthd = hd->info.dscthd;
    double trigia = 0;

    while(cthd != NULL)
    {
        trigia += cthd->info.soluong *
                  cthd->info.dongia *
                  (100.0 + cthd->info.VAT) / 100.0;

        cthd = cthd->next;
    }

    return trigia;
}

bool nhapngay(string &s)
{
    while(true)
    {
        if(!nhapDong(s))
            return false;

        if(chuanhoangay(s))
            return true;

        cout << "Ngay khong hop le! Vui long nhap lai: ";
    }
}

void thongkehoadon(dsnhanvien x)
{
    string tungay, denngay;

    while(true)
    {
        cout << "Nhap tu ngay: ";
        if(!nhapngay(tungay)) return;

        cout << "Nhap den ngay: ";
        if(!nhapngay(denngay)) return;

        if(sosanhngay(tungay, denngay) <= 0)
            break;

        cout << "Tu ngay phai nho hon hoac bang den ngay!\n";
    }

    cout << "\n\t\tDANH SACH HOA DON TRONG KHOANG THOI GIAN\n";
    cout << "Tu ngay: " << tungay
         << "    Den ngay: " << denngay << "\n\n";

    cout << left
         << setw(15) << "SO HOA DON"
         << setw(15) << "NGAY LAP"
         << setw(12) << "LOAI HD"
         << setw(25) << "NHAN VIEN LAP"
         << setw(20) << "TRI GIA" << "\n";

    cout << string(87, '-') << "\n";

    int dem = 0;
    double tongtrigia = 0;

    for(int i = 0; i < x.n; i++)
    {
        if(x.ds[i] == NULL) continue;

        nodehd *hd = x.ds[i]->dshd;

        while(hd != NULL)
        {
            if(hd->daghi == true &&
               namtrongkhoangngay(
                   tungay,
                   hd->info.ngaylaphd,
                   denngay))
            {
                double trigia = timtrigiahd(hd);

                cout << left
                     << setw(15) << hd->info.sohd
                     << setw(15) << hd->info.ngaylaphd
                     << setw(12) << hd->info.loai
                     << setw(25) << (x.ds[i]->ho + " " + x.ds[i]->ten)
                     << fixed << setprecision(2)
                     << trigia << "\n";

                tongtrigia += trigia;
                dem++;
            }

            hd = hd->next;
        }
    }

    if(dem == 0)
    {
        cout << "Khong co hoa don nao trong khoang thoi gian nay!\n";
    }
    else
    {
        cout << string(87, '-') << "\n";
        cout << "Tong so hoa don: " << dem << "\n";
        cout << "Tong tri gia: " << fixed << setprecision(2)
             << tongtrigia << "\n";
    }
}
