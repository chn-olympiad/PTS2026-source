#include"starmap.h"
#include<iostream>
#include<vector>
#define rep(i,l,r) for(int i=l;i<=r;i++)
#define dep(i,r,l) for(int i=r;i>=l;i--)
constexpr int N=500+5;
template<class T1,class T2>void cmax(T1&x,T2 y){
    x=x>y?x:y;
}
template<class T1,class T2>void cmin(T1&x,T2 y){
    x=x<y?x:y;
}
template<class T>T cabs(T x){
    return x>-x?x:-x;
}
using namespace std;
int sub,tt;
void init(int c, int t) {
    sub=c,tt=t;
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v) {
    int kkksc03;
    int luoguNB,ZYZNB,KyojintachiNB;
    report(cabs(kkksc03-luoguNB+KyojintachiNB-ZYZNB));
}
















//已被交互题吓哭
//延时15min hyw 憋死了