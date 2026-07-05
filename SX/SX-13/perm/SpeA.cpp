#include "perm.h"

#include <cstdio>

int C,T;
void init(int c, int t) {
    C=c;
    T=t;
    return;
}
std::vector<int> perm(int n) {
    std::vector<int> vec(n);
    int l=0,r=n-1;
    while(1) {
        int res=query(l,r-1);
        if(res!=0) vec[r]=res;
        else { 
            vec[r]=0;
            break;
        }
        --r;
    }
    l=0;
    while(l<r) {
        int res=query(l+1,n-1);
        if(res!=0) vec[l]=res;
        else { 
            vec[l]=0;
            break;
        }
        ++l;
    }
    return vec;
}
