#pragma once
#include "1_models.h"

//========== HAM HO TRO CHI TIET HOA DON ==========

nodecthd* timcthd(nodecthd*, const char[]);
bool kiemtracthd(const cthd&);
bool kiemtratonkho(char, double, double);

//========== HAM HO TRO HOA DON ==========

nodehd* timhd(const dsnhanvien&, const char[], nhanvien*&);
bool chuanhoahd(hoadon&);
bool kiemtrahd(const hoadon&);

//========== CAC CHUC NANG LAP HOA DON ==========

nodehd* laphoadon(const dsnhanvien&, const hoadon&);
bool themchitiet(nodehd*, nodevt*, const cthd&);
bool xoachitiet(nodehd*, const char[]);
bool xacnhanhoadon(dsnhanvien&, nhanvien*, nodehd*, nodevt*);
bool huyhoadon(nodehd*&);

// ====== TINH TIEN ======
//========== IN HOA DON ==========

double tinhgiatricthd(const cthd&);
double tinhgiatrihd(const hoadon&);
bool inhoadon(const dsnhanvien&, const char[], nodevt*);