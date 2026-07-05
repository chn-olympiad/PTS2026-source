#include<bits/stdc++.h>
#include "starmap.h"
#define For(i,s,t) for(int i=(s);i<=(t);++i)
#define Down(i,s,t) for(int i=(s);i>=(t);--i)
#define inf 0x3f3f3f3f
#define Inf (1ll<<60)
#define ls (i<<1)
#define rs (i<<1|1)
#define lowbit(x) ((x)&(-(x)))
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
inline int max(int x,int y){return x>y ? x : y;}
inline int min(int x,int y){return x<y ? x : y;}
inline ll max(ll x,ll y){return x>y ? x : y;}
inline ll min(ll x,ll y){return x<y ? x : y;}
const int N=505;
void init(int t,int c){

}
int e[N][N],pc[(1<<18)+5];
unordered_set<int> tr[N],init_tr[N];
int a[(1<<18)+5],cnt,nxt[N];
vector<int> op;
void solve(int n, int m, int k, int p, vector<int> u,vector<int> v){
    cnt=0;
    op.clear();
    int lim=(1<<n)-1;
    For(i,0,lim){
        pc[i]=__builtin_popcount(i);
        if(pc[i]==k)
            a[++cnt]=i;
    }
    For(i,0,n) nxt[i]=0;
    For(i,0,m-1){
        --u[i],--v[i];
        nxt[u[i]]|=(1<<v[i]);
        nxt[v[i]]|=(1<<u[i]);
    }
    int st=k*(k-1)/2,nw=m*2;
    bool flag=1;
    while(p-- && flag){
        flag=0;
        For(id,1,cnt){
            int S=a[id],sz=0;
            for(int i=0;i<n;++i)
                if((S>>i)&1)
                    sz+=pc[S&nxt[i]];
            sz/=2;
            if(sz>=st-sz) continue;
            op.emplace_back(S);
            for(int i=0;i<n;++i)
                if((S>>i)&1){
                    nw-=pc[nxt[i]];
                    nxt[i]^=(S^(1<<i));
                    nw+=pc[nxt[i]];
                }
            flag=1;
        }
    }
    nw/=2;
    report(nw);
    vector<int> opid;
    for(int S : op){
        opid.clear();
        For(j,1,n)
            if((S>>j-1)&1)
                opid.emplace_back(j);
        invert(opid);
    }
}
void starmap(int n, int m, int k, int p, vector<int> u,vector<int> v) {
    if(n<=18){
        solve(n,m,k,p,u,v);
        return ;
    }
    For(i,1,n)
        For(j,i+1,n)
            e[i][j]=1;
    For(i,1,n) tr[i].clear(),init_tr[i].clear();
    For(i,0,m-1){
        e[v[i]][u[i]]=0;
        e[u[i]][v[i]]=0;
    }
    For(i,1,n)
        For(j,i+1,n)
            if(e[i][j])
                tr[i].insert(j),tr[j].insert(i);
    For(i,1,n) init_tr[i]=tr[i];
    int nw=m;
    while(1){
        int u=0;
        For(i,1,n)
            if(tr[i].size()>=2){
                u=i;
                break;
            }
        if(!u) break;
        auto it=tr[u].begin();
        int v,w;
        v=(*it),++it;
        w=(*it);
        tr[u].erase(v),tr[u].erase(w);
        tr[v].erase(u),tr[w].erase(u);
        if(tr[v].count(w)){
            tr[w].erase(v),tr[v].erase(w);
            nw+=3;
        }
        else{
            tr[v].insert(w),tr[w].insert(v);
            ++nw;
        }
    }
    report(nw);
    For(i,1,n) tr[i]=init_tr[i];
    while(1){
        int u=0;
        For(i,1,n)
            if(tr[i].size()>=2){
                u=i;
                break;
            }
        if(!u) break;
        auto it=tr[u].begin();
        int v,w;
        v=(*it),++it;
        w=(*it);
        tr[u].erase(v),tr[u].erase(w);
        tr[v].erase(u),tr[w].erase(u);
        if(tr[v].count(w))
            tr[w].erase(v),tr[v].erase(w);
        else
            tr[v].insert(w),tr[w].insert(v);
        invert(vector<int>{u,v,w});
    }
}
