//======================== TOP 10 VAT TU CO DOANH THU CAO NHAT ========================//

struct thongkevt
{
    char ma[11];
    double doanhthu;
};

int sosanhchar(char a[], char b[])
{
    int i = 0;

    while(a[i] == b[i] && a[i] != '\0' && b[i] != '\0')
        i++;

    if(a[i] == b[i]) return 0;
    if(a[i] > b[i]) return 1;

    return -1;
}

void merge(thongkevt dstk[], int l, int m, int r)
{
    thongkevt *tmp = new thongkevt[r - l + 1];

    int i = l;
    int j = m + 1;
    int k = 0;

    while(i <= m && j <= r)
    {
        if(dstk[i].doanhthu >= dstk[j].doanhthu)
            tmp[k++] = dstk[i++];
        else
            tmp[k++] = dstk[j++];
    }

    while(i <= m)
        tmp[k++] = dstk[i++];

    while(j <= r)
        tmp[k++] = dstk[j++];

    for(int z = 0; z < k; z++)
        dstk[l + z] = tmp[z];

    delete[] tmp;
}

void mergesort(thongkevt dstk[], int l, int r)
{
    if(l >= r) return;

    int m = (l + r) / 2;

    mergesort(dstk, l, m);
    mergesort(dstk, m + 1, r);

    merge(dstk, l, m, r);
}

// Dem tong so chi tiet hoa don da ghi
int demchitietthongke(const dsnhanvien &x)
{
    int dem = 0;

    for(int i = 0; i < x.n; i++)
    {
        if(x.ds[i] == NULL) continue;

        nodehd *hd = x.ds[i]->dshd;

        while(hd != NULL)
        {
            if(hd->daghi == true && hd->info.loai == 'X')
            {
                nodecthd *ct = hd->info.dscthd;

                while(ct != NULL)
                {
                    dem++;
                    ct = ct->next;
                }
            }

            hd = hd->next;
        }
    }

    return dem;
}

void in10vattu(const dsnhanvien &x, nodevt *root)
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

    int max = demchitietthongke(x);

    if(max == 0)
    {
        cout << "Khong co chi tiet hoa don xuat nao!\n";
        return;
    }

    thongkevt *dstk = new thongkevt[max];
    int dem = 0;

    for(int i = 0; i < x.n; i++)
    {
        if(x.ds[i] == NULL) continue;

        nodehd *hd = x.ds[i]->dshd;

        while(hd != NULL)
        {
            if(hd->info.loai == 'X' &&
               hd->daghi == true &&
               namtrongkhoangngay(
                   tungay,
                   hd->info.ngaylaphd,
                   denngay))
            {
                nodecthd *ct = hd->info.dscthd;

                while(ct != NULL)
                {
                    int j;

                    for(j = 0; j < dem; j++)
                    {
                        if(sosanhchar(dstk[j].ma, ct->info.mavt) == 0)
                            break;
                    }

                    double thanhtien =
                        ct->info.soluong *
                        ct->info.dongia *
                        (100.0 + ct->info.VAT) / 100.0;

                    if(j < dem)
                    {
                        dstk[j].doanhthu += thanhtien;
                    }
                    else
                    {
                        coppy(dstk[dem].ma, ct->info.mavt);
                        dstk[dem].doanhthu = thanhtien;
                        dem++;
                    }

                    ct = ct->next;
                }
            }

            hd = hd->next;
        }
    }

    if(dem == 0)
    {
        cout << "Khong co vat tu nao co doanh thu trong khoang nay!\n";
        delete[] dstk;
        return;
    }

    mergesort(dstk, 0, dem - 1);

    cout << "\nTOP 10 VAT TU CO DOANH THU CAO NHAT\n\n";

    cout << left
         << setw(8) << "HANG"
         << setw(15) << "MA VAT TU"
         << setw(30) << "TEN VAT TU"
         << "DOANH THU\n";

    cout << string(75, '-') << "\n";

    for(int i = 0; i < dem && i < 10; i++)
    {
        nodevt *p = timvt(root, dstk[i].ma);

        cout << left
             << setw(8) << i + 1
             << setw(15) << dstk[i].ma;

        if(p != NULL)
            cout << setw(30) << p->info.tenvt;
        else
            cout << setw(30) << "(Vat tu da xoa)";

        cout << fixed << setprecision(2)
             << dstk[i].doanhthu << "\n";
    }

    delete[] dstk;
}
