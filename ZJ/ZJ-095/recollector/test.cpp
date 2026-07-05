#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define pb push_back
const ll N=5050,mod=998244353;
ll c,T,n,x,y,p[N],len[N],f[N],sz[N],d[N],ct,res,b[N],pp[N][N];
vector<ll> e[N];
ll qp(ll a,ll b){ll ct=1;while(b){if(b&1) ct=ct*a%mod;a=a*a%mod,b>>=1;}return ct;}
void dfs(ll x,ll fa){
    ll tot=0;f[x]=fa;sz[x]=1;
    d[x]=d[fa]+1;ct+=d[x]-1;
    len[x]=1;
    for(auto y:e[x])
        if(y!=fa){
            dfs(y,x);
            // tot+=len[y];
            for(int i=1;i<=n;i++)
                (pp[x][i]+=pp[y][i])%=mod;
            sz[x]+=sz[y];
        }
    tot=qp(tot,mod-2)%mod;
    for(auto y:e[x])
        if(y!=fa){
            // p[y]=len[y]*tot%mod;
            // (len[x]+=len[y]*p[y]%mod)%=mod;
            
        }
    if(e[x].size()==1&&x!=1) pp[x][1]=1;
}
bool a[N],ok[N];ll tlen[N];
ll calc(ll x,ll fa){
    ll res=1,tot=0;tlen[x]=1;
    for(auto y:e[x])
        if(y!=fa){
            (res*=calc(y,x))%=mod;
            if(a[y]) tlen[x]=tlen[y]+1;
            tot+=tlen[y];
        }
    if(tlen[x]==1) return res;
    return (res*(tlen[x]-1)%mod*qp(tot,mod-2)%mod)%mod;
}
bool chk(ll x,ll fa){
    bool flag=0;
    for(auto y:e[x])
        if(y!=fa){
            if(!chk(y,x)) return 0;
            if(a[y]){
                if(flag) return 0;
                flag=1;
            }
        }
    if(!flag&&(e[x].size()>1||x==1)) return 0;
    return 1;
}
void add(ll x){
    for(int i=2;i<=n;i++)
        if(a[i]) (b[i]+=x)%=mod;
}
void dfs2(ll x){
    if(x>n){
        if(chk(1,0))
            // (res+=calc(1,0)*calc2()%mod)%=mod;
            add(calc(1,0));
        return;
    }
    a[x]=0,dfs2(x+1);if(!ok[f[x]]) a[x]=1,ok[f[x]]=1,dfs2(x+1),ok[f[x]]=0;
}
int main(){
    ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    freopen("recollector1.in","r",stdin);
    // freopen("recollector.out","w",stdout);
    cin>>c>>T;
    while(T--){
        cin>>n;ct=0;res=0;
        for(int i=1;i<=n;i++) e[i].clear(),b[i]=0,p[i]=1;
        for(int i=1;i<n;i++) cin>>x>>y,e[x].pb(y),e[y].pb(x);
        dfs(1,0);
        // if(1<=c&&c<=5){
            // dfs2(2);
            // for(int i=2;i<=n;i++) (res+=b[i]*sz[i]%mod)%=mod,cout<<b[i]<<" ";
            // cout<<((ct-res)%mod+mod)%mod<<"\n";
            // for(int i=2;i<=n;i++) cout<<p[i]<<" ";cout<<"\n";
        // }else{
            res=0;
            for(int i=2;i<=n;i++) (res+=p[i]*sz[i]%mod)%=mod;
            // ,cout<<p[i]<<" ";
            cout<<((ct-res)%mod+mod)%mod<<"\n";
        // }
    }
    return 0;
}
/*
g++ recollector.cpp -o t -O2 -fsanitize=undefined
g++ recollector.cpp -o t -std=gnu++14 -O2 -static
./t
*/