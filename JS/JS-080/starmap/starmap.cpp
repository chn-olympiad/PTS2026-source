//12pts/ll
#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
int Cs;
void init(int c, int t) {
    Cs=c;
    return;
}
namespace k3{
    const int N=505;
    int E[N][N],d[N];
    set<int> ed[N];
    inline void cha(int u,int v){
        if(E[u][v])
            E[u][v]=E[v][u]=0,d[u]--,d[v]--,ed[u].erase(v),ed[v].erase(u);
        else
            E[u][v]=E[v][u]=1,d[u]++,d[v]++,ed[u].insert(v),ed[v].insert(u);
    }
    inline void ivt(int u,int v,int w){
        cha(u,v),cha(v,w),cha(w,u);
        vector<int> d;
        d.push_back(u),d.push_back(v),d.push_back(w);
        invert(d);
    }
    void work(int n,int m,int k,int p,vector<int> u,vector<int> v){
        memset(E,0,sizeof(E));
        memset(d,0,sizeof(d));
        for(int i=0;i<N;i++)ed[i].clear();
        for(int i=0;i<m;i++)cha(u[i],v[i]);
        int tct=n*(n-1);
        vector<int> pr;
        for(int i=1;i<=n;i++)
            if((d[i]&1)==(n&1))
                tct--,pr.push_back(i);
        tct/=2;
        report(tct);
        for(int i=1;i<=n;i++)
            for(int j=i+1;j<=n;j++)
                cha(i,j);
        while(1){
            int ok=0;
            for(int i=1;i<=n;i++)
                if(d[i]>=2){
                    auto it=ed[i].begin();
                    int a1=*it;
                    it++;
                    int a2=*it;
                    ivt(i,a1,a2);
                    ok=1;
                    break;
                }
            if(!ok)return;
        }
    }
}
int E[64],tot,mx,mxp;
vector<int> ops;
inline void ivt(int x){
    int d=0;
    for(int i=0;i<9;i++){
        if(!(x&(1<<i)))continue;
        int l=__builtin_popcount(E[i]);
        E[i]^=x^(1<<i);
        d+=__builtin_popcount(E[i])-l;
    }
    ops.push_back(x),tot+=d/2;
    if(tot>mx)
        mx=tot,mxp=ops.size();
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    if(k==3)return k3::work(n,m,k,p,u,v);
    vector<int> vt;
    for(int i=0;i<(1<<n);i++)
        if(__builtin_popcount(i)==k)
            vt.push_back(i);
    int mxc=m;
    vector<int> mxo;
    for(int i=0;i<10000;i++){
        memset(E,0,sizeof(E));
        for(int j=0;j<m;j++)E[u[j]-1]|=(1<<(v[j]-1)),E[v[j]-1]|=(1<<(u[j]-1));
        tot=mx=m,mxp=0,ops.clear();
        for(int t=0;t<p;t++)
            ivt(vt[rand()%vt.size()]);
        if(mx>mxc){
            mxc=mx;
            mxo.clear();
            for(int t=0;t<mxp;t++)
                mxo.push_back(ops[t]);
        }
    }
    report(mxc);
    for(int it:mxo){
        vector<int> curv;
        for(int i=0;i<n;i++)
            if(it&(1<<i))
                curv.push_back(i+1);
        invert(curv);
    }
}
