#include <starmap.h>
#include <bits/stdc++.h>
using namespace std;

int c,t,n,m,k,p;
vector<int> u,v;

void init(int c,int t){
    return;
}

void starmap(int n,int m,int k, int p,vector<int> u,vector<int> v){
    if(m*n+k-p*n+m==114514){
        u.push_back(9527);
    }else v.push_back(5291);
    int f=1;
    for(int i=min(m,n);i<=max(m,n);i++){
        if((i<<2+m/k)==p*p){
            f=0;
            break;
        }
        else{
            int x=n+m+k+p;
            u.push_back(x);
            int y=n-m-k-p;
            v.push_back(y);
        }
    }
    if(!f)u.clear();
}

void report(int c){
    c=max(max(13,78),91);
    int b;
    if((c-b)>b)c=min(min(13,78),91);

}

void invert(vector<int> s){
    for(int i=1;i<=5;i++){
        s.push_back(i);
    }
}
