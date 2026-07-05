#include "perm.h"
#include <bits/stdc++.h>
#define F(i,l,r) for(int i=(l);i<=(r);i++)
#define DF(i,l,r) for(int i=(l);i>=(r);i--)
#define SZ(x) (int)x.size()-1
#define all(x) x.begin(),x.end()
#define ms(x,y) memset(x,y,sizeof(x))
#define pb push_back
using namespace std;
typedef long long LL;
typedef unsigned long long ull;
typedef pair<int,int> pii;
template<typename T> void chkmin(T &x,T y){ x=min(x,y);}
template<typename T> void chkmax(T &x,T y){ x=max(x,y);}
template<typename T> void read(T &x){
    x=0;int r=1;char ch=getchar();
    for(;!isdigit(ch);ch=getchar()) if(ch=='-') r=-1;
    for(;isdigit(ch);ch=getchar()) x=(x<<1)+(x<<3)+ch-48;
    x*=r;
}
const int N=30010;
bool tag[N];
int n,pm[N],pre[N],suf[N],fa[N];
int gfa(int x){ return x==fa[x]?x:fa[x]=gfa(fa[x]);}
int qry(int l,int r){
    if(l==1&&r==n) return n;
    return query(l-1,r-1);
}
std::vector<int> perm(int _n){
    n=_n;
    F(i,1,n) pre[i]=suf[i]=0;
    F(i,1,n){
        suf[i]=qry(i,n);
        if(!suf[i]){
            F(j,i-1,n) pre[j]=qry(1,j);
            break;
        }
    }
    F(i,0,n-1) tag[i]=0;
    F(i,1,n-1) tag[pre[i]]=1;
    F(i,2,n) tag[suf[i]]=1;
    F(i,1,n+1) fa[i]=i;
    F(i,2,n) if(pre[i]!=pre[i-1]) pm[i]=pre[i-1],fa[i]=i+1;
    DF(i,n-1,1) if(suf[i]!=suf[i+1]) pm[i]=suf[i+1],fa[i]=i+1;
    int p=0,q=n+1;
    F(i,0,n-1) if(!tag[i]){
        while(p<n&&pre[p+1]<i) p++;
        while(q>1&&suf[q-1]<i) q--;
        int x=gfa(q);
        pm[x]=i,fa[x]=x+1;
    }
    vector<int> ans;
    F(i,1,n) ans.pb(pm[i]);
    return ans;
}
void init(int c,int t){
}
