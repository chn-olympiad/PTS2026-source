// day1 120 zen me fan???
// fan mao xian
// day1 day2 jia qi lai hai mei noip gao...
// why oi so hard
#include <bits/stdc++.h>
#define ll long long
using namespace std;

const ll mod=998244353;

ll qkp(ll a,ll k){
    ll ans=1;
    while (k){
        if (k&1)ans*=a,ans%=mod;
        a*=a,a%=mod;
        k>>=1;
    }
    return ans;
}

inline ll read(){
    ll x=0;char c=getchar();
    while (!isdigit(c))c=getchar();
    while (isdigit(c))x=(x<<1)+(x<<3)+(c^48),c=getchar();
    return x;
}

namespace sub1{
    ll rt,deg[100005];
    ll calc(ll u,ll v){
        if (u==rt){
            if (v==rt)return 1;
            return 2;
        }else{
            if (v==u)return 1;
            if (v==rt)return 2;
            return 3;
        }
    }
    void solve(){
        ll n;
        cin >> n;
        for (ll i=1;i<n;i++){
            ll u,v;
            cin >> u >> v;
            deg[u]++,deg[v]++;
        }
        rt=0;
        for (ll i=1;i<=n;i++){
            if (deg[i]>=n-1)rt=i;
        }
        ll m;
        cin >> m;
        for (ll i=1;i<=m;i++){
            ll s,t,ox,oy,r;
            cin >> s >> t >> ox >> oy >> r;
                vector<ll> lj;
                if (s!=t)lj.push_back(rt);
                lj.push_back(s);
                lj.push_back(t);
                sort(lj.begin(),lj.end());
                lj.erase(unique(lj.begin(),lj.end()),lj.end());
                ll ans=0;
                for (ll i:lj){
                    if (!ox&&i!=s)continue;
                    for (ll j:lj){
                        if (!oy&&j!=t)continue;
                        ans+=(calc(i,j)<=r);
                    }
                }
                cout<< ans<<"\n";

        }
    }
}

namespace sub2{
    vector<ll> vct[100005];
    ll son[100005],dep[100005],F[100005],sz[100005],top[100005];
    void dfs(ll root,ll fa){
        sz[root]=1;
        dep[root]=dep[fa]+1;
        F[root]=fa;
        for (ll i:vct[root]){
            if (i!=fa){
                dfs(i,root);
                if (sz[i]>sz[son[root]])son[root]=i;
                sz[root]+=sz[i];
            }
        }
    }
    void dfs2(ll root,ll fa,ll tp){
        top[root]=tp;
        if (son[root])dfs2(son[root],root,tp);
        for (ll i:vct[root]){
            if (i!=fa&&i!=son[root]){
                dfs2(i,root,i);
            }
        }
    }
    ll lca(ll u,ll v){
        while (top[u]!=top[v]){
            if (dep[top[u]]<dep[top[v]])v=F[top[v]];
            else u=F[top[u]];
        }
        return (dep[u]<dep[v]?u:v);
    }
    void solve(){
        ll n;
        cin >> n;
        for (ll i=1;i<n;i++){
            ll u,v;
            cin >> u >> v;
            vct[u].push_back(v);
            vct[v].push_back(u);
        }
        dfs(1,0);
        dfs2(1,0,1);
        ll m;
        cin >> m;
        for (ll i=1;i<=m;i++){
            ll s,t,ox,oy,r;
            cin >> s >> t >> ox >> oy >> r;
            if (ox==0&&oy==0){
                if (s==t)cout<< "1\n";
                else cout<<"0\n";
            }else if (ox==1&&oy==1){
                ll l=lca(s,t);
                cout<< dep[s]+dep[t]-2*dep[l]+1<<"\n";
            }else if (ox==1||oy==1){
                cout<<"1\n";
            }
        }
    }
};

namespace sub56{
    vector<ll> vct[100005],son[100005];
    ll mxd[100005],F[100005],a[100005];
    const ll mod=998244853;
    unsigned ll hsh[100005];
    unsigned ll shift(unsigned ll x){
        x^=x<<13;
        x^=x>>7;
        x^=x<<15;
        return x;
    }
    bool cmp(ll a,ll b){
        if (a==b)return 0;
        if (mxd[a]>mxd[b])return 1;
        if (mxd[a]<mxd[b])return 0;
        for (ll i=0;i<min(son[a].size(),son[b].size());i++){
            if (hsh[son[a][i]]==hsh[son[b][i]])continue;
            return cmp(son[a][i],son[b][i]);
        }
        return son[a].size()>son[b].size();
    }
    void dfs(ll root,ll fa){
        F[root]=fa;
        son[root].clear();
        mxd[root]=0;
        for (ll i:vct[root]){
            if (i!=fa){
                son[root].push_back(i);
                dfs(i,root);
                mxd[root]=max(mxd[root],mxd[i]+1);
            }
        }
        hsh[root]=1;
        sort(son[root].begin(),son[root].end(),cmp);
        for (ll i:son[root])hsh[root]+=shift(hsh[i]);
    }

    void solve(){
        ll n;
        cin >> n;
        for (ll i=1;i<=n-1;i++){
            ll u,v;
            cin >> u >> v;
            vct[u].push_back(v);
            vct[v].push_back(u);
        }
        ll m;
        cin >> m;
        for (ll i=1;i<=m;i++){
            ll s,t,ox,oy,r;
            cin >> s >> t >> ox >> oy >> r;
            dfs(s,0);
            ll rk=1;
            for (ll j=1;j<=n;j++){
                if (cmp(j,t))rk++;
                if (rk>r)break;
            }
            //cout<<"??"<<rk<<"\n";
            if (rk<=r)cout<<"1\n";
            else cout<<"0\n";
        }
    }
};

int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin.tie(0);cout.tie(0);
    ios::sync_with_stdio(false);
    ll c;
    cin >> c;
    if (c==1){
        sub1::solve();
    }else if (c==2){
        sub2::solve();
    }else{
        sub56::solve();
    }
    return 0;
}
