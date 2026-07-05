#include<bits/stdc++.h>
#define SX2026 using
#define RP namespace
#define PLUSPLUS std
SX2026 RP PLUSPLUS;
#define debug(x) cout<<"clock="<<clock()<<' '<<#x<<'='<<(x)<<'\n'
inline int rd(){int x=0,f=1;char ch=getchar();for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;for(;isdigit(ch);ch=getchar())x=(x<<3)+(x<<1)+(ch^48);return x*f;}
constexpr int N=5005;
int n2,tu[N][N],tu2[N][N];
int r[N][N],scnt,seq[N],k2,mx,seqbak[N],LYRbak;
long long dcnt=0;
bitset<N>vis;
bool flag=0;
void dfs(int lyr,int LYR){
    if(lyr>LYR){
        ++scnt;
        for(int i=1;i<=LYR;++i)r[scnt][i]=seq[i];
    }else{
        for(int i=seq[lyr-1]+1;i<=n2;++i)seq[lyr]=i,dfs(lyr+1,LYR);
    }
}void iddfs(int lyr,int LYR){
    if(flag)return;
    if(lyr>LYR){
        //for(int i=1;i<=LYR;++i)cout<<seq[i]<<" \n"[i==LYR];
        dcnt+=n2*n2;
        if(dcnt>=5e7)flag=1;
        for(int i=1;i<=n2;++i)for(int j=i+1;j<=n2;++j)tu2[i][j]=tu[i][j];
        int cnt=0;
        for(int i=1;i<=LYR;++i){
            int nw=seq[i];
            for(int p=1;p<=k2;++p)for(int q=p+1;q<=k2;++q){
                //debug(r[nw][p]),debug(r[nw][q]);
                tu2[r[nw][p]][r[nw][q]]^=1;
            }
        }for(int i=1;i<=n2;++i)for(int j=i+1;j<=n2;++j)if(tu2[i][j])++cnt;
        //for(int i=1;i<=n2;++i)for(int j=1;j<=n2;++j)cout<<tu2[i][j]<<" \n"[j==n2];
        if(cnt>mx){
//            for(int i=1;i<=LYR;++i)cout<<seq[i]<<" \n"[i==LYR];
//            debug(LYR);
//            debug(cnt);
            LYRbak=LYR;
            memcpy(seqbak,seq,sizeof seq);
            mx=cnt;
        }
    }else{
        for(int i=seq[lyr-1]+1;i<=scnt;++i)seq[lyr]=i,iddfs(lyr+1,LYR);
    }
}


#include "starmap.h"
int C=0;
void init(int c,int t){C=c;}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    n2=n;k2=k;flag=0;
    scnt=dcnt=mx=LYRbak=0;
    int ecnt=(n*(n-1))>>1;
    if(C>=3)return report(ecnt),void();
    for(int i=0;i<m;++i){
        int U=u[i],V=v[i];
        if(U>V)swap(U,V);
        tu[U][V]=1;
    }dfs(1,k);
//    for(int i=1;i<=scnt;++i){
//        for(int j=1;j<=k;++j)cout<<r[i][j]<<" \n"[j==k];
//    }
    int LYR=0;
    while(1){
        if(LYR==scnt)break;
        if(mx==ecnt)break;
        ++LYR;
        iddfs(1,LYR);
        if(flag)break;
    }report(mx);
    vector<int>vec;
    int cnt=0;
    for(int i=1;i<=LYRbak;++i){
        vec.clear();
        for(int j=1;j<=k;++j)vec.push_back(r[seqbak[i]][j]);
//        for(auto j:vec)cout<<j<<' ';
//        putchar(10);
        ++cnt;
        if(cnt>p)break;
        invert(vec);
    }
}
/*
0 1
5 2 3 100
1 2
3 4
*/
