#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}

using VI=vector<int>;

const int N=505;

int E[N][N],have[2][N],ans,ca,cb,K,n;

void solve(VI x,int c,int d){
    x.push_back(c);
    x.push_back(d);
    invert(x);
}

void work(int a,int b,bool nd=0){
    int c1=0;
    for(int j=1;j<=n;++j){
        have[0][j]=E[a][j];
        have[1][j]=E[b][j];
    }
    for(int j=1;j<=n;++j) if(j!=a&&j!=b)
        for(int k=j+1;k<=n;++k) if(k!=a&&k!=b&&!E[j][k]){
            int d1=have[0][j]+have[1][k];
            int d2=have[1][j]+have[0][k];
            vector<int> oth;
            for(int p=1;p<=n&&oth.size()<K-2;++p)
                if(p!=a&&p!=b&&p!=j&&p!=k)
                    oth.push_back(p);
            if(d1<d2){
                have[0][j]^=1;
                have[1][k]^=1;
                if(nd){
                    solve(oth,a,b);
                    solve(oth,a,j);
                    solve(oth,b,k);
                    solve(oth,j,k);
                }
            } else {
                have[1][j]^=1;
                have[0][k]^=1;
                if(nd){
                    solve(oth,a,b);
                    solve(oth,a,k);
                    solve(oth,b,j);
                    solve(oth,j,k);
                }
            }
            have[0][b]^=1;
        }
    c1=(n-2)*(n-3)/2;
    for(int j=1;j<=n;++j) if(a!=j) c1+=have[0][j];
    for(int j=1;j<=n;++j) if(a!=j&&j!=b) c1+=have[1][j];
    if(c1>ans){
        ans=c1,ca=a,cb=b;
    }
}

void starmap(int nn, int m, int k, int p, VI u,VI v) {
    n=nn;
    K=k;
    for(int i=1;i<=n;++i) for(int j=1;j<=n;++j)
        E[i][j]=0;
    for(int i=0;i<m;++i) E[u[i]][v[i]]=E[v[i]][u[i]]=1;
    if(k==2){
        report(n*(n-1)/2);
        for(int i=1;i<=n;++i)
            for(int j=i+1;j<=n;++j)
                if(!E[i][j])
                    invert({i,j});
        return;
    }
    if(1ll*n*n*n*n*n>1e8){
        report(m);
        return;
    }
    ans=m;
    for(int a=1;a<=n;++a){
        for(int b=a+1;b<=n;++b){
            work(a,b);
        }
    }
    report(ans);
    work(ca,cb,1);
}
