//GZ-024 贵州省织金育才学校 宋载航 
#include<bits/stdc++.h>
#include<chrono>
using namespace std;
using ll=long long;
using db=double;
//mt19937 rd(chrono::system_clock::now().time_since_epoch().count());
char *p1,*p2,buf[1<<20];
#define nc() (p1==p2 && (p2=(p1=buf)+fread(buf,1,100000,stdin),p1==p2)?EOF:*p1++)
inline void read(ll &x){
    x=0;
    ll f=1;
    char c=nc();
    while(c<48||c>57){
        if(c=='-') f=-1;
        c=nc();
    }
    while(c>=48&&c<=57){
        x=(x<<3)+(x<<1)+(c^48);
        c=nc();
    }
    x*=f;
}
inline void write(ll x){
    if(x<0) x=-x,putchar('-');
    if(x>9) write(x/10);
    putchar(x%10^48);
}
const ll N=5009,mod=998244353;
ll c,t;
ll n,u,v,fat[N],lst[N],len[N],inv[N],ans,sum,p;
vector<ll> G[N];
bitset<N> hson,vis;
inline ll qpow(ll x,ll y){
    ll res=1;
    while(y){
        if(y&1) res=res*x%mod;
        y>>=1;
        x=x*x%mod;
    }
    return res;
}
void dfs(ll cur,ll fa){
    for(auto i:G[cur]){
        if(i==fa) continue;
        fat[i]=cur;
        lst[cur]=max(lst[cur],i);
        dfs(i,cur);
    }
}
void dfs1(ll cur,ll fa,ll cnt){
    sum+=cnt;
    len[cur]=1;
    ll lsum=0,hs=0;
    for(auto i:G[cur]){
        if(i==fa) continue;
        if(hson[i]){
            hs=i;
            dfs1(i,cur,cnt);
            len[cur]+=len[i];
        }
        else{
            dfs1(i,cur,cnt+1);
        }
        lsum+=len[i];
    }
    if(hs) p=p*len[hs]%mod*inv[lsum]%mod;
}
void BF(ll x){
    if(x==n+1){
        for(int i=1;i<=n;i++){
            len[i]=0;
        }
        sum=0,p=1;
        dfs1(1,0,0);
//        cout<<sum<<" "<<p<<"\n";
        ans=(ans+sum*p%mod)%mod;
        return ;
    }
    if(vis[fat[x]]){
        BF(x+1);
    }
    else{
        if(x==lst[fat[x]]){
            hson[x]=1;
            vis[fat[x]]=1;
            BF(x+1);
            hson[x]=0;
            vis[fat[x]]=0;
        }
        else{
            hson[x]=1;
            vis[fat[x]]=1;
            BF(x+1);
            hson[x]=0;
            vis[fat[x]]=0;
            BF(x+1);
        }
    }
}
inline void solve(){
    cin>>n;
    for(int i=1;i<n;i++){
        cin>>u>>v;
        G[u].emplace_back(v);
        G[v].emplace_back(u);
    }
    dfs(1,0);
    BF(2);
    cout<<ans<<"\n";
    for(int i=1;i<=n;i++){
        fat[i]=0;
        lst[i]=0;
        G[i].clear();
    }
    vis.reset();
    hson.reset();
    ans=0;
}
signed main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
    cin>>c>>t;
    for(int i=1;i<=5000;i++){
        inv[i]=qpow(i,mod-2);
    }
    while(t--) solve();
    return 0;
}
