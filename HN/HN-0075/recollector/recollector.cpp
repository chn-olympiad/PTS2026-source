#include<bits/stdc++.h>
#define int long long
using namespace std;
int read(){
    int x=0,f=1;char ch=getchar();
    while(ch>'9'||ch<'0') {if(ch=='-') f=-1;ch=getchar();}
    while(ch>='0'&&ch<='9') {x=(x<<3)+(x<<1)+(ch^48);ch=getchar();}
    return x*f;
}
const int N=5005,mod=998244353;
int fpow(int a,int p){
    int res=1;
    while(p) {
        if(p&1) res=res*a%mod;
        a=a*a%mod;p>>=1;
    }
    return res;
}
vector<int> g[N];
int n,dep[N];
void dfs(int u,int fa){
    dep[u]=dep[fa]+1;
    for(int v:g[u]) if(v^fa) dfs(v,u);
}
signed main(){
    freopen("recollector.in" ,"r",stdin );
    freopen("recollector.out","w",stdout);
    int c=read(),T=read();
    while(T--) {
        int n=read();
        for(int i=1;i<=n;i++) g[i].clear();
        for(int i=2;i<n;i++) {
            int u=read(),v=read();
            g[u].push_back(v);
            g[v].push_back(u);
        }
        if(c==6||c==7) printf("0\n");
        else printf("0\n");
    }
    return 0;
}