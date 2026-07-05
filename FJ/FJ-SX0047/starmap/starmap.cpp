#include<bits/stdc++.h>
#include "starmap.h"
#define LL long long
#define fr(x) freopen(#x".in","r",stdin);freopen(#x".out","w",stdout);
#define P pair<int,int>
#define fi first
#define se second
#define vec vector<int>
#define sz(x) ((int)(x).size())
using namespace std;
const int N=505;
mt19937 rnd(time(0));
int id,n;
bitset<N>e[N];
vector<vec>ans;
void init(int c, int t) {
    id=c;
    return;
}
inline void upd(vec g){
    ans.push_back(g);
    int n=sz(g);
    for(int i=0;i<n;i++) for(int j=0;j<i;j++)
        e[g[i]][g[j]].flip(),e[g[j]][g[i]].flip();
}
inline int cg(vec g){
    int c=0,n=sz(g);
    for(int i=0;i<n;i++) for(int j=0;j<i;j++)
        c+=e[g[i]][g[j]];
    return n*(n-1)/2-2*c;
}
void starmap(int n, int m, int k, int p, vec u,vec v){
    for(int i=1;i<=n;i++) e[i].reset();ans.clear();
    for(int i=0;i<m;i++) e[u[i]][v[i]]=e[v[i]][u[i]]=1;
    if(1<=id&&id<=4){
        int c=m;
        vector<vec>g;
        for(int i=0;i<(1<<n);i++) if(__builtin_popcount(i)==k){
            vec h;
            for(int j=0;j<n;j++) if(i>>j&1) h.push_back(j+1);
            g.push_back(h);
        }
        while(p){
            vec MX;int mx=0;
            for(auto i:g){
                int t=cg(i);
                if(t>mx) mx=t,MX=i;
            }
            if(mx>0) upd(MX),c+=mx,p--;
            else break;
        }
        report(c);
        for(auto i:ans) invert(i);
        return;
    }
    if(5<=id&&id<=7){
        int c=m;
        for(int i=1;i<=n;i++) for(int j=1;j<i;j++) for(int k=1;k<j;k++)
            if(!e[i][j]&&!e[j][k]&&!e[k][i]&&p>=1) upd({i,j,k}),c+=3,p--;
        for(int T=1;T<=10&&p;T++){
            
            for(int i=1;i<=n;i++) for(int j=1;j<i;j++) for(int k=1;k<j;k++)
                if((!e[i][j])+(!e[j][k])+(!e[k][i])==2&&p>=1) upd({i,j,k}),c++,p--;
        }
        
        report(c);
        for(auto i:ans) invert(i);
        return;
    }
}