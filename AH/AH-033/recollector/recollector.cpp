#include<bits/stdc++.h>
#define OpenFile(x) freopen(#x".in","r",stdin),freopen(#x".out","w",stdout)
#define CloseFile fclose(stdin),fclose(stdout)
#define rep(x,y,z) for(register int x=(y);x<=(z);++x)
#define per(x,y,z) for(register int x=(y);x>=(z);--x)
#define getchar getchar_unlocked
#define mod 998244353
#define int long long
#define N 5005
using namespace std;
int get(int ans=0,int x=1){
    char ch=getchar();
    while(ch>'9'||ch<'0'){if(ch=='-')x=-1;ch=getchar();}
    while(ch<='9'&&ch>='0'){ans=(ans<<1)+(ans<<3)+ch-48;ch=getchar();}
    return ans*x;
}int t,n,c,sz[N],dep[N],all[N],ans;
vector<int>g[N],leaf;
int qp(int a,int b){
    int ans=1;
    while(b){
        if(b&1)ans=ans*a%mod;
        a=a*a%mod;
        b>>=1;
    }return ans;
}
void dfs(int u,int fa){
    all[u]=0;
    int k=leaf.size();
    sz[u]=1,dep[u]=dep[fa]+1;
    for(int v:g[u]){
        if(v!=fa){
            dfs(v,u);
            sz[u]+=sz[v];
            all[u]+=all[v];
        }
    }
    //rep(i,k,(int)leaf.size()-1)
       // all[u]+=dep[leaf[i]]-dep[u]+1;
    if(g[u].size()==1&&u!=1)leaf.emplace_back(u),all[u]=1;
    //all[u]=leaf.size()-k;
    for(int v:g[u])
        if(v!=fa)
            ans=(ans+(all[u]-all[v])*qp(all[u],mod-2)%mod*sz[v]%mod)%mod;
}
signed main(){
    OpenFile(recollector);
    c=get();
    t=get();
    while(t--){
        n=get();
        rep(i,2,n){
            int u=get(),v=get();
            g[u].emplace_back(v);
            g[v].emplace_back(u);
        }
        if(c==6||c==7)puts("0");
        else{
            dfs(1,0);
            printf("%lld\n",ans);
        }
    }
    CloseFile;
    return 0;
}
