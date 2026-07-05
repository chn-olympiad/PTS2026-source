#include <bits/stdc++.h>
#include "starmap.h"

using namespace std;

using ll = long long;

int lg[1<<18],pc[1<<18];

void init(int c,int t){
    for (int i=2; i<(1<<18); i++){
        lg[i]=lg[i/2]+1;
    }
    for (int i=0; i<(1<<18); i++){
        pc[i]=__builtin_popcount(i);
    }
    return;
}
void invert(vector<int> s);
void report(int c);

const int N = 5e3+3;

int n,m,k,p,u[N*N],v[N*N],e[N][N],deg[N];
int ms[N],f[1<<18];
vector<vector<int> > rt;

void flp(int s){
    vector<int> fp;
    for (int i=1; i<=n; i++){
        if (s>>(i-1)&1) fp.push_back(i);
    }
    rt.push_back(fp);
    for (int i=1; i<=n; i++){
        for (int j=1; j<=n; j++){
            if (i!=j && (s>>(j-1)&1) && (s>>(i-1)&1)){
                e[i][j]^=1;
            }
        }
    }
}

void brt(){
    rt.clear();
    for (int i=1; i<=n; i++){
        for (int j=1; j<=n; j++) e[i][j]=0;
    }
    for (int i=1; i<=m; i++){
        e[u[i]][v[i]]=e[v[i]][u[i]]=1;
    }
    for (int _=1; _<=p; _++){
        for (int i=1; i<=n; i++) ms[i]=0;
        for (int i=1; i<=n; i++){
            for (int j=1; j<=n; j++){
                if (i!=j && e[i][j]) ms[i]|=1<<j-1;
            }
        }
        for (int s=0; s<(1<<n); s++){
            int x=lg[s&-s]+1;
            int t=s&-s; t=s-t;
            f[s]=f[t]+pc[t&ms[x]];
        }
        int wt=-1,mx=0;
        for (int s=0; s<(1<<n); s++){
            if (pc[s]!=k) continue;
            int ad=k*(k-1)/2-2*f[s];
            if (ad>mx){
                mx=ad,wt=s;
            }
        }
        if (wt==-1) break;
        flp(wt);
    }
    int ans=0;
    for (int i=1; i<=n; i++){
        for (int j=1; j<i; j++){
            ans+=e[i][j];
        }
    }
    report(ans);
    for (auto u : rt) invert(u);
}

int mn[N];

void starmap(int _n,int _m,int _k,int _p,vector<int> _u,vector<int> _v){
    n=_n,m=_m,k=_k,p=_p;
    for (int i=1; i<=m; i++){
        u[i]=_u[i-1],v[i]=_v[i-1];
    }
    if (n<=18){
        brt();
        return;
    }
    for (int i=1; i<=n; i++){
        deg[i]=0;
    }
    for (int i=1; i<=m; i++){
        deg[u[i]]++;
        deg[v[i]]++;
    }
    int cnt=0;
    for (int i=0; i<=n; i++){
        mn[i]=1e9;
    }
    for (int i=0; i<=n; i++){
        if (mn[i]!=1e9) continue;
        mn[i]=i;
        queue<int> q;
        q.push(i);
        while (q.size()){
            int x=q.front();
            q.pop();
            mn[x]=i;
            for (int j=0; j<k && j<=x; j++){
                int nw=x-j+(k-1-j);
                if (mn[nw]==1e9){
                    mn[nw]=i;
                    q.push(nw);
                }
            }
        }
    }
    cnt=n*(n-1)/2;
    for (int i=1; i<=n; i++){
        cnt-=mn[n-1-deg[i]];
    }
    report(cnt);
}

/*
- x,y,n,m
- open the warnings
- memory limit and array bounds
*/