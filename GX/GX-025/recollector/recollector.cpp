#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll N = 1.5e3+7,mod = 998244353;
typedef pair<ll,ll> P;
ll read(){
    ll a = 1,ans = 0;
    char x = getchar();
    while(x < '0'||x > '9'){
        if(x == '-')a = -1;
        x = getchar();
    }
    while(x >= '0'&&x <= '9'){
        ans = ans*10+x-'0';
        x = getchar();
    }
    return ans*a;
}
vector<ll> G[N];
ll ksm(ll x,ll y){
    ll ans = 1;
    while(y){
        if(y&1)ans = ans*x%mod;
        x = x*x%mod;y /= 2;
    }
    return ans;
}
ll siz[N];
struct mat{
    ll siz,f[N];
    const mat operator*(mat x){
        mat tmp;
        tmp.siz = siz + x.siz;
        if(siz == 0)return x;
        for(int i = 0;i <= tmp.siz;i++)tmp.f[i] = 0;
        for(ll i = 1;i <= tmp.siz;i ++){
            for(int j = max(0ll,i-x.siz);j <= min(siz,i-1);j ++){
                (tmp.f[i] += f[j]*x.f[i-j])%=mod;
            }
        }
        return tmp;
    }
}dp[N];
mat tree[N*4];
void build(ll id,ll l,ll r,ll x){
    if(l == r){
        tree[id] = dp[G[x][l]];
        return;
    }
    ll mid = l+r >> 1;
    build(id*2,l,mid,x);build(id*2+1,mid+1,r,x);
    tree[id] = tree[id*2]*tree[id*2+1];
}
mat query(ll id,ll l,ll r,ll x){
    if((l > x)||(r < x)){
        return tree[id];
    }
    ll mid = l+r >> 1;
    mat tmp = {0,{0}};
    if(l != mid||l != x){
        tmp = query(id*2,l,mid,x);
    }
    if(r != mid+1||r != x){
        tmp = tmp*query(id*2+1,mid+1,r,x);
    }
    return tmp;
}
ll ans = 0;
void dfs(ll x,ll f){
    siz[x] = 1;
    for(int i = 0;i < G[x].size();i ++){
        ll y = G[x][i];
        if(y == f){
            swap(G[x][0],G[x][i]);
            continue;
        }
        dfs(y,x);
        siz[x] += siz[y];
    }
    for(int i = 0;i <= siz[x];i ++)dp[x].f[i] = 0;
    if(x != 1&&G[x].size() == 1){
        dp[x].siz = 1;dp[x].f[1] = 1;
        return;
    }else if((G[x].size() == 2&&x != 1)||(x==1&&G[x].size() == 1)){
        ll y = (x == 1?G[x][0]:G[x][1]);
        dp[x].siz = dp[y].siz+1;
        for(int i = 2;i <= dp[x].siz;i ++){
            dp[x].f[i] = dp[y].f[i-1];
        }
    // cout<<x<<" : ";
    // for(int i = 1;i <= dp[x].siz;i ++){
    //     cout<<dp[x].f[i]<<" ";
    // }cout<<endl;
        return;
    }
    build(1,(f==0?0:1),G[x].size()-1,x);
    for(int i = (f == 0?0:1);i < G[x].size();i ++){
        ll y = G[x][i];
        mat tmp = query(1,(f == 0?0:1),G[x].size()-1,i);
    //     cout<<y<<"->tmp : ";
    // for(int i = 1;i <= tmp.siz;i ++){
    //     cout<<tmp.f[i]<<" ";
    // }cout<<endl;
        for(int j = 1;j <= dp[y].siz;j ++){
            for(int k = 1;k <= tmp.siz;k ++){
                dp[x].siz = max(dp[x].siz,j+1ll);
                (dp[x].f[j+1] += (j)*tmp.f[k]%mod*dp[y].f[j]%mod*ksm(j+k,mod-2)%mod)%=mod;
                //cout<<(j)*tmp.f[k]%mod*dp[y].f[j]%mod<<"/"<<j+k<<endl;
                (ans += (k)*dp[y].f[j]%mod*tmp.f[k]%mod*ksm(j+k,mod-2)%mod*siz[y]%mod)%=mod;
            }
        }
    }
    // cout<<x<<" : ";
    // for(int i = 1;i <= dp[x].siz;i ++){
    //     cout<<dp[x].f[i]<<" ";
    // }cout<<endl;
}
void work(){
    ll n = read();
    memset(dp,0,sizeof(dp));
    for(int i = 1;i <= n;i ++)G[i].clear();
    for(int i = 1;i < n;i ++){
        ll u = read(),v = read();
        G[u].push_back(v);
        G[v].push_back(u);
    }
    // for(int i = 1;i <= n;i ++){
    //     cout<<i<<" : ";
    //     for(int j = 0;j < G[i].size();j ++){
    //         cout<<G[i][j]<<" ";
    //     }cout<<endl;
    // }
    ans = 0;
    dfs(1,0);
    //ans = -ans;for(int i = 2;i <= n;i ++)ans = (ans + siz[i] + mod)%mod;
    printf("%lld\n",(ans+mod)%mod);
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ll c = read(),T = read();
    while(T--){
        work();
    }
    return 0;
}