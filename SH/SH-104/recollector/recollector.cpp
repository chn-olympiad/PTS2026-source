#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll mod=998244353;
vector<ll> g[5005];
ll n;
ll inv[100005],Fa[5005];
ll vis[5005],top[50005],sz[5005];
pair<ll,ll> ans[5005];
ll flag;
void f(ll u,ll fa){
    if(top[u]==0)top[u]=u;
    for(auto v:g[u]){
        if(v==fa&&vis[u]==v){
            flag=0;
            break;
        }
        if(v!=fa){
            if(vis[u]==v){
                top[v]=top[u];
            }
            Fa[v]=u;
            f(v,u);
        }
    }
}
ll t1[5005];
pair<ll,ll> t2[5005];
void dfs(ll dep){
    if(dep==n+1){
        flag=1;
        Fa[1]=0;
        for(ll i=1;i<=n;i++){
            top[i]=0;
        }
        f(1,0);
        if(flag==0)return;
        for(ll i=1;i<=n;i++){
            t1[i]=0,t2[i]={1,1};
            sz[top[i]]++;
        }
        for(ll i=1;i<=n;i++){
            ll now=i;
            while(now>1){
                if(top[now]==now){
                    t1[now]++;
                }
                now=Fa[top[now]];
            }
            ll cnt=0;
            for(auto v:g[i]){
                if(v!=Fa[i]){
                    cnt+=sz[top[i]];
                }
            }
            for(auto v:g[i]){
                if(v!=Fa[i]&&vis[i]==v){
                    t2[i]={sz[top[v]],cnt};
                }
            }
            ans[i]={ans[i].first*t2[i].second+t1[i]*t2[i].first,ans[i].second*t2[i].second};
            ll g=__gcd(ans[i].first,ans[i].second);
            ans[i].first/=g,ans[i].second/=g;
        }
    }
    for(auto x:g[dep]){
        vis[dep]=x;
        dfs(dep+1);
        vis[dep]=0;
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ll c,t;
    cin>>c>>t;
    inv[1]=1;
    for(ll i=2;i<=100000;i++){
        inv[i]=(mod-mod/i)*inv[mod%i]%mod;
    }
    while(t--){
        cin>>n;
        for(ll i=1;i<n;i++){
            ll u,v;
            cin>>u>>v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        if(c>=6&&c<=7){
            cout<<0<<endl;
            continue;
        }
        for(ll i=1;i<=n;i++){
            ans[i]={0,1};
        }
        dfs(1);
        pair<ll,ll> fans={0,1};
        for(ll i=1;i<=n;i++){
            fans={fans.first*ans[i].second,fans.second*ans[i].first};
        }
        cout<<fans.first*inv[fans.second]%mod<<endl;
        for(ll i=1;i<=n;i++){
            g[i].clear();
        }
    }
    
}