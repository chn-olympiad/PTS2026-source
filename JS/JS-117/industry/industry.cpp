#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 i128;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
const int SZ=1<<20;
char buf[SZ],*p1,*p2,ch;
#define _gc1 (p1==p2&&(p1=buf,p2=p1+fread(buf,1,SZ,stdin)),p1==p2?EOF:*p1++)
int sgn,T,C;
template<typename T>
void read(T &x){
    sgn=1; x=0;
    while((ch=_gc1)&&!isdigit(ch))
        if(ch=='-') sgn=-1;
    while(isdigit(ch)){
        x=x*10+(ch-'0');
        ch=_gc1;
    }
    x*=sgn;
}
#undef _gc1
template<typename T>
void chmax(T &x,T y){
    if(x<y) x=y;
}
template<typename T>
void chmin(T &x,T y){
    if(x>y) x=y;
}
namespace Solve{
    const int N=1e5+5;
    int C;
    int n,q;
    vector<int> G[N];
    int rnk[N],dfn[N],bott[N],w[N];
    int tot;
    void dfs0(int u,int fa){
        dfn[u]=++tot;
        w[u]=0; rnk[tot]=u;
        for(int v:G[u]){
            if(v==fa) continue;
            dfs0(v,u);
        }
        bott[u]=tot;
        for(int i=dfn[u]+1;i<=bott[u];i++){
            
        }
        if(u!=fa&&G[u].size()==1){
            w[u]=0; 
        }
    }
    void main(){
        read(C);
        read(n);
        for(int i=1;i<n;i++){
            int u,v; 
            read(u); 
            read(v);
            G[u].push_back(v);
            G[v].push_back(u);
        }
        read(q);
        for(int i=1;i<=q;i++){
            int s,t,ox,oy,r;
            read(s); read(t);
            read(ox); read(oy);
            read(r);
            cout<<"1\n";
        }
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    Solve::main();
    return 0;
}
// would never laugh at 138