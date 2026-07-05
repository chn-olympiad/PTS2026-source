#include "perm.h"
#include<cstdio>
#include<vector>
#include<cassert>
#include<cstring>
#include<iostream>
#include<algorithm>
using namespace std;
typedef long long LL;
const int N=30009;
int P[N],Q[N],n;
int f[N],g[N];
bool vis[N];
void init(int c, int t) {
    return;
}
int qry(int l,int r){
    if(l>r) return 0;
    if(!l&&r==n-1) return n;
    if(!l){
        if(P[r]!=-1) return P[r];
        return P[r]=query(l,r);
    }
    if(r==n-1){
        if(Q[l]!=-1) return Q[l];
        return Q[l]=query(l,r);
    }
    // assert(0);
    return -1;
}
std::vector<int> perm(int _n) {
    n=_n;
    for(int i=0;i<n;i++) P[i]=Q[i]=-1,vis[i]=0;
    int t=n-1;
    while(qry(0,t)){
        t--;
    }
    t++;//pos[0]=t
    vector<int> res(n,-1);
    res[t]=0;
    for(int i=0;i<n;i++) f[i]=g[i]=0;
    f[t]=g[t]=t;
    vis[0]=1;
    for(int i=t;i<=n-2;i++) if(qry(0,i)^qry(0,i+1)) res[i+1]=qry(0,i),g[i+1]=i+1,vis[res[i+1]]=1;
    for(int i=t;i;i--) if(qry(i,n-1)^qry(i-1,n-1)) res[i-1]=qry(i,n-1),f[i-1]=i-1,vis[res[i-1]]=1;
    // printf("t = %d: ",t); for(int i=0;i<n;i++) printf("%d ",res[i]); puts("");
    for(int i=n-2;i>=t;i--) if(!g[i]) g[i]=g[i+1];
    for(int i=1;i<=t;i++) if(!f[i]) f[i]=f[i-1];
    int p=t-1,q=t+1,v=1;
    while(v<n){
        while(v<n&&vis[v]) v++;
        if(v==n) break;
        while(p>=0&&res[p]!=-1) p--;
        while(q<n&&res[q]!=-1) q++;
        // printf("%d %d %d\n",p,q,v);
        if(q==n||p>=0&&res[f[p]]<res[g[q]]){
            res[p]=v;
            v++,p--;
            continue;
        }
        else{
            res[q]=v;
            v++,q++;
            continue;
        }
        // assert(0);
    }
    // printf("res: "); for(int &x:res) printf("%d ",x); puts("");
    return res;
}
