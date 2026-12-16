
//======================= HAM CHUAN HOA===========================//

//bool lakhoangtrang(char);
//
//void inhoa(string &s)
//void inhoa(char s[])
//
//void xoakhoangtrang2dau(string &s)
//void xoakhoangtrang2dau(char s[])
//
//void xoatoanbokhoangtrang(string &s)
//void xoatoanbokhoangtrang(char s[])
//
//void gopkhoangtrang(string &s)  neu co nhieu khoang trang thi chi gop thanh 1 khoang trang duy nhat
//void gopkhoangtrang(char s[])
//
//void chuanhoama(string &s)	 in hoa va xoa toan bo dau cach
//void chuanhoama(char s[])
//
//void chuanhoa(string &s)  	in hoa + xoa khoang trang 2 dau + gop toan bo khoang trang o giua thanh 1 khoang trang duy nhat
//void chuanhoa(char s[])







bool lakhoangtrang(char c){
    return c == ' ' || c == '\t' || c == '\n' ||
           c == '\r' || c == '\v' || c == '\f';
}


void inhoa(string &s){
    for(int i = 0; i < s.length(); i++){
        if(s[i] >= 'a' && s[i] <= 'z'){
            s[i] -= 32;
        }
    }
}

void inhoa(char s[]){
    for(int i = 0; s[i] != '\0'; i++){
        if(s[i] >= 'a' && s[i] <= 'z'){
            s[i] -= 32;
        }
    }
}

void xoakhoangtrang2dau(string &s){
    int i = 0;
    int j = s.length() - 1;

    while(i <= j && lakhoangtrang(s[i])) i++;
    while(j >= i && lakhoangtrang(s[j])) j--;

    int k = 0;

    for(; i <= j; i++){
        s[k++] = s[i];
    }

    s.resize(k);
}

void xoakhoangtrang2dau(char s[]){
    int i = 0;
    int j = 0;

    while(s[j] != '\0') j++;
    j--;

    while(i <= j && lakhoangtrang(s[i])) i++;
    while(j >= i && lakhoangtrang(s[j])) j--;

    int k = 0;

    for(; i <= j; i++){
        s[k++] = s[i];
    }

    s[k] = '\0';
}
void xoatoanbokhoangtrang(string &s){
    int k = 0;

    for(int i = 0; i < s.length(); i++){
        if(!lakhoangtrang(s[i])){
            s[k++] = s[i];
        }
    }

    s.resize(k);
}

void xoatoanbokhoangtrang(char s[]){
    int k = 0;

    for(int i = 0; s[i] != '\0'; i++){
        if(!lakhoangtrang(s[i])){
            s[k++] = s[i];
        }
    }

    s[k] = '\0';
}

void gopkhoangtrang(string &s){
    int j = 0;

    for(int i = 0; i < (int)s.length(); i++){
        if(lakhoangtrang(s[i])){
            if(j > 0 && s[j - 1] == ' '){
                continue;
            }
            s[j++] = ' ';
        }
        else{
            s[j++] = s[i];
        }
    }

    s.resize(j);
}



void gopkhoangtrang(char s[]){
    int j = 0;

    for(int i = 0; s[i] != '\0'; i++){
        if(lakhoangtrang(s[i])){
            if(j > 0 && s[j - 1] == ' '){
                continue;
            }
            s[j++] = ' ';
        }
        else{
            s[j++] = s[i];
        }
    }

    s[j] = '\0';
}

void chuanhoama(string &s){
	xoatoanbokhoangtrang(s);
	inhoa(s);
}

void chuanhoama(char s[]){
	xoatoanbokhoangtrang(s);
	inhoa(s);
}


void chuanhoa(string &s){
	xoakhoangtrang2dau(s);
	gopkhoangtrang(s);
	inhoa(s);
}

void chuanhoa(char s[]){
	xoakhoangtrang2dau(s);
	gopkhoangtrang(s);
	inhoa(s);

}
