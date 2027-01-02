#include "utils.h"
#include <climits>
#include <sstream>
#include <cmath>
using namespace std;

bool lachuso(char c){
    if(c >= '0' && c <= '9') return true;
    
    return false;
}
bool lakhoangtrang(char c){
    if(c == '\t' || c == ' ' || c == '\n' || c == '\f' || c == '\v' || c == '\r')
        return true;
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
    
    int so{0};
    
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
    for(int i{0}; ; i++){
        if(a[i] < b[i]) return -1;
        if(a[i] > b[i]) return 1;
        
        if(a[i] == '\0') return 0;
    }
}

void chuanhoama(char ma[]){
    xoatoanbokhoangtrang(ma);
    inhoama(ma);
}
void chuanhoama(string& ma){
    xoatoanbokhoangtrang(ma);
    inhoama(ma);
}

void inhoama(char ma[]){
    for(int i{0}; ma[i] != '\0'; i++){
        if(ma[i] >= 'a' && ma[i] <= 'z')
            ma[i] -= 32;
    }
}

void inhoama(string& s){
    for(char& c: s){
        if(c >= 'a' && c <= 'z')
            c -= 32;
    }
}

bool chuakhoangtrang(const char s[]){
    for(int i{0}; s[i] != '\0'; i++){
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

void xoakhoangtranghaidau(char c[]){
    int i = 0;
    while(c[i] != '\0') i++;
    int left = 0;
    int right = i - 1;
    while(left <= right && lakhoangtrang(c[left])) left++;
    while(left <= right && lakhoangtrang(c[right])) right--;
    int dodaimoi = right-left + 1;
    for(int i{0}; i < dodaimoi; i++){
        c[i] = c[left];
        left++;
    }
    c[dodaimoi] = '\0';
}

void xoakhoangtranghaidau(string& s){
    int n = s.length();
    int left = 0;
    int right = n - 1;
    while(left <= right && lakhoangtrang(s[left]))
        left++;
    while(right >= left && lakhoangtrang(s[right]))
        right--;
    
    string temp;
    for(int i{left}; i <= right; i++){
        temp += s[i];
    }
    s = temp;

}

void xoatoanbokhoangtrang(char ma[]){
    int j{};
    for(int i{0}; ma[i] != '\0'; i++){
        if(!lakhoangtrang(ma[i])){
            ma[j] = ma[i];
            j++;
        }
    }
    ma[j] = '\0';
}

void xoatoanbokhoangtrang(string& ma){
    string temp{};
    for(char c: ma){
        if(!lakhoangtrang(c)){
            temp += c;
        }
    }
    ma = temp;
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
    int k{};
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
    
    for(int i{0}; i < 3; i++){
        xoatoanbokhoangtrang(ds[i]);
        if(!kiemtrasonguyen(ds[i])) return false;
    }
    return true;
}

//chuyen ngay thang nam thanh so
bool tachngay(const string& s, int& ngay, int& thang, int& nam){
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
    if(!tachngay(s, ngay, thang, nam)) return false;
    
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
    
    if(!tachngay(a, n1, t1, y1)) return -2;
    if(!tachngay(b, n2, t2, y2)) return -2;
    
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