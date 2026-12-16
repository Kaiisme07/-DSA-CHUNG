#pragma once
#include <string>

// ===== KIEM TRA KY TU =====

bool lachuso(char);
bool lakhoangtrang(char);

// ===== KIEM TRA VA CHUYEN DOI SO =====

bool ronghoactoankhoangtrang(const std::string&);
bool kiemtrasonguyen(const std::string&);

int chuyenthanhso(const std::string&);
bool chuyenthanhdouble(const std::string&, double&);

// ===== XU LY MA VA CHUOI =====

int sosanhma(const char[], const char[]);

void chuanhoama(char[]);
void chuanhoama(std::string&);

void inhoama(char[]);
void inhoama(std::string&);

bool chuakhoangtrang(const char[]);
bool chuakhoangtrang(const std::string&);

void xoakhoangtranghaidau(char[]);
void xoakhoangtranghaidau(std::string&);

void xoatoanbokhoangtrang(char[]);
void xoatoanbokhoangtrang(std::string&);

// ===== XU LY NGAY THANG =====

bool namnhuan(int);
int songaytrongthang(int, int);

bool tachchuoingay(const std::string&, std::string[]);
bool tachngay(const std::string&, int&, int&, int&);
bool chuanhoangay(std::string&);

int sosanhngay(const std::string&, const std::string&);

bool namtrongkhoangngay(
    const std::string& tungay,
    const std::string& dangxet,
    const std::string& denngay
);