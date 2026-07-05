#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;


void init(int c, int t) {
    return;
}
int __CNT=0;
int n,m,k,LIM;
bool g[505][505];
void qinv(vector<int> vec){
    for(int i=0;i<(int)vec.size();i++)
        for(int j=i+1;j<(int)vec.size();j++)
            g[vec[i]][vec[j]]^=1,g[vec[j]][vec[i]]^=1;
    if(__CNT>=LIM)return ;
    __CNT++;
    invert(vec);
}
int deg[505];
void solve1(){
    int cnt=0;
    memset(deg,0,sizeof(deg));
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++)deg[i]+=g[i][j];
    for(int i=1;i<=n;i++)if((deg[i]&1)!=(n-1&1))cnt++;
    report(n*(n-1)/2-cnt/2);
    for(int i=1;i<n;i++)
        for(int j=i+1;j<n;j++)
            if(!g[i][j])qinv({i,j,n});
    vector<int> nod={};
    for(int i=1;i<n;i++)if(!g[i][n])nod.push_back(i);
    for(int i=0;i+1<(int)nod.size();i+=2)
        qinv({nod[i],nod[i+1],n});
}
void rep(){
    int fx=(k*(k-1)/2)&1,fy=m&1;
    memset(deg,0,sizeof(deg));
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++)deg[i]+=g[i][j];
    // cerr<<n<<' '<<m<<' '<<k<<endl;
    // for(int i=1;i<=n;i++)cerr<<deg[i]<<' ';cerr<<endl;
    // cerr<<n<<' '<<k<<endl;
    if(k&1){
        int cnt=0;
        for(int i=1;i<=n;i++)if((deg[i]&1)!=(n-1&1))cnt++;
        bool fl=1;
        for(int i=1;i<=n;i++)fl&=((deg[i]&1)==(n-1&1));
        int p=n*(n-1)/2-cnt/2;
        if(!fx)while((p&1)!=fy)p-=1+2*fl;
        report(p);
    }else{
        int p=n*(n-1)/2;
        if(!fx)while((p&1)!=fy)p--;
        report(p);
    }
}
void starmap(int _n, int _m, int _k, int _p, std::vector<int> _u,
    std::vector<int> _v) {
    n=_n;m=_m;k=_k;LIM=_p;__CNT=0;
    memset(g,0,sizeof(g));
    for(int i=0;i<m;i++)g[_u[i]][_v[i]]=g[_v[i]][_u[i]]=1;
    if(k==3)return solve1();
    else rep();
}
