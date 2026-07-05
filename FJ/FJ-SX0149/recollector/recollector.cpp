#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
using namespace std;
inline int read(){
    char c=getchar();
    int ans=0,f=1;
    while(c<48||c>57) (c==45?f=-1:1),c=getchar();
    while(c>=48&&c<=57) ans=(ans<<1)+(ans<<3)+(c^48),c=getchar();
    return ans*f;
}
const int N=5010,mod=998244353;
inline void add(int &x,int y){x=(x+y)%mod;}
vector<int>a[N];
void exgcd(int a,int b,int &x,int &y){if (b==0) x=1,y=0;else exgcd(b,a%b,y,x),y-=a/b*x;}
inline int inv(int a){int x,y;exgcd(a,mod,x,y);return (x%mod+mod)%mod;}
map<pii,int>mp;
int vis[N],sum,f[N],sz[N],sum1,n;
void dfs(int u,int fa){
    if (sum==0) return ;
    int len=0;
    int cnt=0;
    sz[u]=1;
    int xx=0;
    for (auto v:a[u]) if (v^fa){
        xx++;
        dfs(v,u);
        sz[u]+=sz[v];
        len+=f[v];
        cnt+=vis[mp[{min(u,v),max(u,v)}]];
    }
    if (cnt!=1&&xx>0){sum=0;return ;}
    len=inv(len);
    for (auto v:a[u]) if (v^fa){
        if (vis[mp[{min(u,v),max(u,v)}]]) sum=sum*f[v]%mod*len%mod,f[u]=f[v];
        else sum1+=sz[v];
    }
    f[u]++;
}
inline void solve(){
    n=read();
    mp.clear();
    for (int i=1;i<=n;i++) a[i].clear();
    for (int i=1,u,v;i<n;i++) u=read(),v=read(),a[u].push_back(v),a[v].push_back(u),mp[{min(u,v),max(u,v)}]=i;
    if (n>20){puts("0");return ;}
    int ans=0;
    for (int i=0;i<(1<<n-1);i++){
        for (int i=1;i<=n;i++) f[i]=0;
        sum=1,sum1=0;
        for (int j=0;j<n-1;j++) if ((i>>j)&1) vis[j+1]=1;else vis[j+1]=0;
        dfs(1,0);
        add(ans,sum*sum1%mod);
    }
    printf("%lld\n",ans);
}
signed main(){
// freopen("recollector2.in","r",stdin);
   freopen("recollector.in","r",stdin);
   freopen("recollector.out","w",stdout);
    int c=read(),T=read();
    while(T--) solve();
    return 0;
}
