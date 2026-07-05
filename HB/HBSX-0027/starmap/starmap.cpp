#include <bits/stdc++.h>    
#include "starmap.h"
const int N=505;
int C,T,n,m,k,p;
void init(int c, int t){C=c,T=t;}

void starmap(int _n, int _m, int _k, int _p, std::vector<int> u,std::vector<int> v){
    n=_n,m=_m,k=_k,p=_p;
    
    report(n*(n-1)/2);
}   

/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
*/