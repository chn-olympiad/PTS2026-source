#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
const int N=10;
bitset<25> B[25];
int n,m,k;
int p[505][25],ps[25],mx[25],S;
int cnt;
struct node{
    bitset<30> F[30];
    void re(){
        for(int i=0;i<m;i++) F[i]=0;
    }
    void ins(bitset<30> x){
        for(int i=m-1;i>=0;i--){
            if(x[i]){
                if(F[i].count()==0){
                    F[i]=x; return;
                }
                else{
                    x^=F[i];
                }
            }
        }
    }
    int ans;
    void dfs(int x,bitset<30> y){
        int t=y.count();
        if(t>ans) ans=t;
        if(x>=m) return;
        dfs(x+1,y);
        dfs(x+1,y^F[x]);
    }
    int qur(bitset<30> x){
        ans=0;
        dfs(0,x);
        return ans;
    }
}f1;
int id(int x,int y){// x < y
    int c=0;
    for(int i=1;i<x;i++) c=c+n-i;
    return c+y-x-1;
}
void dfs(int x,int c,int sz){
    if(c+n-x+1<k) return;
    if(c>k) return;
    if(c==k){
        if(sz>S){
            S=sz;
            for(int i=1;i<=k;i++) mx[i]=ps[i];
        }
    }
    if(x>n){
        return;
    }
    dfs(x+1,c,sz);
    
    c++; ps[c]=x;
    for(int i=1;i<c;i++) sz=sz-B[ps[i]][x]+(!B[ps[i]][x]);
    dfs(x+1,c,sz);
}

void dfs2(int x,int c,int sz){
    if(c+n-x+1<k) return;
    if(c>k) return;
    if(c==k){
        bitset<30> msk=0;
        for(int i=1;i<=k;i++){
            for(int j=i+1;j<=k;j++){
                msk[id(ps[i],ps[j])]=1;
            }
        }
        f1.ins(msk);
    }
    if(x>n){
        return;
    }
    dfs2(x+1,c,sz);
    
    c++; ps[c]=x;
    for(int i=1;i<c;i++) sz=sz-B[ps[i]][x]+(!B[ps[i]][x]);
    dfs2(x+1,c,sz);
}
vector<int> ans;
int an;
void starmap(int nn, int mm, int kk, int pp, std::vector<int> u,
    std::vector<int> v) {
    an=0; ans.clear();
    n=nn,m=n*(n-1)/2,k=kk;
    for(int i=1;i<=n;i++) B[i]=0;
    for(int i=0;i<mm;i++){
        B[u[i]][v[i]]=1;
    }
    if(k==2){
        report(m);
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                if(!B[i][j]){
                    ans.clear(); ans.push_back(i); ans.push_back(j);
                    invert(ans);
                }
            }
        }
        return;
    }
    if(n<=8){
        int lst=0;
        // cerr<<m<<"??\n";
        f1.re();
        dfs2(1,0,0);
        bitset<30> msk=0;
        for(int i=0;i<m;i++) msk[i]=0;
        for(int i=0;i<mm;i++){
            msk[id(u[i],v[i])]=1;
        }
        lst=f1.qur(msk);
        report(lst);
    }
    cnt=0;
    while(pp--){
        S=-1;
        dfs(1,0,0);
        if(S<0) break;
        for(int i=1;i<=k;i++){
            for(int j=1;j<i;j++){
                if(B[mx[j]][mx[i]]) B[mx[j]][mx[i]]=0;
                else B[mx[j]][mx[i]]=1;
            }
        }
        cnt++;
        for(int i=1;i<=k;i++) p[cnt][i]=mx[i];
    }
    int c=0;
    for(int i=1;i<=n;i++){
        for(int j=1;j<i;j++) c+=B[j][i];
    }
    // cout<<c<<"\n";
    // for(int i=1;i<=n;i++){
    //     for(int j=1;j<=n;j++) cout<<B[i][j]; puts("");
    // }
    // cout<<c<<" "<<lst<<"!!\n";
    if(n>8) report(c);
    vector<int> nw; nw.clear();
    for(int i=1;i<=cnt;i++){
        nw.clear();
        for(int j=1;j<=k;j++) nw.push_back(p[i][j]);
        invert(nw);
    }
}
/*
nan yi dp
nan yi tan xin???: mei ci xuan zui you cao zuo
wang luoliu?????
n*p,biao shi yi ge dian shi fou zai zhe ci cao zuo
mei lie k ge 1

----------------------
gui na
xin jia yi ge dian:
1.k=3:
zhi qian ding duo yi tiao 0 bian

guan cha yi xia,neng jin xing shen me yang de qu fan

xian xing ji

*/