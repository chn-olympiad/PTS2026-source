#include<bits/stdc++.h>
#define int long long
#define N 1000005
#define mod 998244353
using namespace std;
int c,t,n,m,a[N],dep[N],fa[N],son[N],sz[N],sum[N],num[N],r[N];
vector<int> g[N];
int f[N];
bool vis[25];
int qmi(int a,int b){
    int res=1;
    while(b){
        if(b&1) res=(res*a)%mod;
        a=(a*a)%mod;
        b>>=1;
    }
    return res;
}
void dfs(int u,int fa){
    dep[u]=dep[fa]+1,::fa[u]=fa;
    for(auto x:g[u]){
        if(x==fa) continue;
        dfs(x,u);
    }
}
bool check(int s){
    memset(vis,0,sizeof(vis));
    for(int i=1;i<=n;i++){
        int cnt=0; bool f=1;
        for(auto x:g[i]){
            if(x==fa[i]) continue;
            // cout<<x<<" "<<s<<"\n";
            cnt+=(s>>(x-1)&1); f=0;
            if(s>>(x-1)&1) vis[x]=1;
        }
        // cout<<i<<" "<<cnt<<" "<<f<<"\n";
        if(cnt!=1&&!f) return 0;
        if(s>>(i-1)&1) vis[i]=1;
    }
    memset(son,0,sizeof(son));
    for(int i=1;i<=n;i++){
        for(auto x:g[i]) if(x!=fa[i]&&vis[x]) son[i]=x;
    }
    return 1;
}
bool op[25][25];
int get_heavy(int u,int fa,int siz){
    if(!son[u]) return siz;
    op[u][son[u]]=op[son[u]][u]=1;
    return get_heavy(son[u],u,siz+1);
}
void help(int u,int d){
    num[u]=d;
    // cout<<u<<" "<<d<<"\n";
    for(auto x:g[u]){
        if(x==fa[u]) continue;
        // cout<<u<<" "<<x<<" "<<op[u][x]<<"\n";
        // cout<<"LK: "<<x<<" "<<vis[u]<<" "<<vis[x]<<"\n";
        help(x,d+(!op[u][x]));
    }
}
void get(){
    memset(op,0,sizeof(op));
    for(int i=1;i<=n;i++) sz[i]=get_heavy(i,0,1),f[i]=0,sum[i]=0,num[i]=0;
    // cout<<"SIZ: "; for(int i=1;i<=n;i++) cout<<sz[i]<<" "; cout<<"\n";
    for(int i=1;i<=n;i++) for(auto x:g[i]) if(x!=fa[i]) sum[i]+=sz[x];
    int gl=1;
    for(int i=1;i<=n;i++){
        if(!vis[i]) continue;
        int x=fa[i];
        // cout<<sz[i]<<" "<<sum[x]<<"\n";
        f[i]=sz[i]*qmi(sum[x],mod-2)%mod;
        gl=gl*f[i]%mod;
    }
    help(1,0);
    for(int i=1;i<=n;i++) r[i]=(r[i]+gl*num[i]%mod)%mod;
    // for(int i=1;i<=n;i++) cout<<gl*num[i]<<" "; cout<<"\n";
    // for(int i=1;i<=n;i++) cout<<f[i]<<" ";
    // cout<<"\n";
    // cout<<"GAILV: "<<gl<<"\n";

}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin.tie(0)->sync_with_stdio(0);
    cin>>c>>t;
    while(t--){
        cin>>n;
        for(int i=1;i<=n;i++) g[i].clear(),r[i]=0;
        int siz1=0,siz2=0;
        for(int i=1;i<n;i++){
            int x,y;
            cin>>x>>y;
            g[x].push_back(y);
            g[y].push_back(x);
        }
        for(int i=1;i<=n;i++) siz1+=(g[i].size()==1),siz2+=(g[i].size()==2);
        if((c>=6&&c<=7)||(siz1==2&&siz2==n-2)||n==1){
            cout<<0<<"\n";
            continue;
        }
        dfs(1,0);
        int res=0;
        for(int s=1;s<(1<<n);s++){
            if((s&1)||!check(s)) continue;
            // cout<<"OK"<<endl;
            // cout<<s<<"\n";
            // for(int i=1;i<=n;i++) cout<<vis[i]<<" ";
            // cout<<"\n";
            get();
            // cout<<endl;
        }
        for(int i=1;i<=n;i++) res=(res+r[i])%mod;
        cout<<res<<"\n";
        // cout<<endl;
        // cout<<"TBC\n";
    }
}