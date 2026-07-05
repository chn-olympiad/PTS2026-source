#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
int testid,T;
void init(int c,int t) { testid=c,T=t; }
bitset<210> bit[210];
vector<int> id[210];
bool vis[(1<<18)+10];
vector<int> merge(vector<int> x,vector<int> y)
{
    for(int i:x) vis[i]=!vis[i];
    for(int i:y) vis[i]=!vis[i];
    vector<int> gt;
    for(int i:x) if(vis[i]) gt.push_back(i);
    for(int i:y) if(vis[i]) gt.push_back(i);
    for(int i:x) vis[i]=!vis[i];
    for(int i:y) vis[i]=!vis[i];
    return gt;
}
int N;
void insert(int wh,bitset<210> now)
{
    vector<int> vec; vec.push_back(wh);
    for(int i=1; i<=N*(N-1)/2; ++i)
    {
        if(now[i]==0) continue;
        if(bit[i][i]==0) return bit[i]=now,id[i]=vec,void();
        now^=bit[i],vec=merge(vec,id[i]);
    }
}
int get_id(int u,int v) { if(u>v) swap(u,v); return (2*N-u)*(u-1)/2+v-u; }
int tt;
mt19937 rnd(time(0));
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
    ++tt;
    N=n;
    if(1<=testid && testid<=4 || n<=18)
    {
        for(int i=1; i<=n*(n-1)/2; ++i) bit[i].reset(),id[i].clear();
        for(int i=0; i<(1<<n); ++i)
        {
            if(__builtin_popcount(i)!=k) continue;
            bitset<210> now;
            for(int j=1; j<=n; ++j)
            {
                if(!(i>>j-1&1)) continue;
                for(int k=j+1; k<=n; ++k)
                {
                    if(!(i>>k-1&1)) continue;
                    now[get_id(j,k)]=1;
                }
            }
            insert(i,now);
        }
        for(int i=n*(n-1)/2; i>=1; --i)
        {
            for(int j=i+1; j<=n*(n-1)/2; ++j)
            {
                if(bit[j][j]!=0 && bit[i][j]!=0)
                {
                    bit[i]^=bit[j],id[i]=merge(id[i],id[j]);
                }
            }
        }
        bitset<210> now;
        for(int i=0; i<m; ++i) now[get_id(u[i],v[i])]=1;
        vector<int> vec;
        for(int i=1; i<=n*(n-1)/2; ++i)
        {
            if(bit[i][i]!=0 && now[i]==0) now^=bit[i],vec=merge(vec,id[i]);
        }
        int axans=now.count(); vector<int> axvec=vec;
        int ccnt=0;
        while(ccnt<=5e6 && axans!=n*(n-1)/2)
        {
            double t=1e1;
            while(t>=1e-20 && ++ccnt<=5e6)
            {
                int wz=rnd()%(n*(n-1)/2)+1;
                while(bit[wz][wz]==0) wz=rnd()%(n*(n-1)/2)+1;
                int gtans=(now^bit[wz]).count(),delta=now.count()-gtans;
                if(exp(-delta/t)*UINT_MAX>rnd())
                {
                    now^=bit[wz],vec=merge(vec,id[wz]);
                    if(axans<gtans) axans=gtans,axvec=vec;
                }
                t*=0.99999;
            }
        }
        report(axans);
        for(int i:axvec)
        {
            vector<int> gt;
            for(int j=1; j<=n; ++j)
            {
                if(i>>j-1&1) gt.push_back(j);
            }
            invert(gt);
        }
    }
}
