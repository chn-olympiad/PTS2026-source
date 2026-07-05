//神秘概统题拼尽全力无法战胜只会O(n^3)遗憾离场
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define rep(i, a, b) for(ll i=a;i<=b;i++)
#define rrep(i, a, b) for(ll i=a;i>=b;i--)
const ll MOD=998244353, N=5009;
ll C, T;
ll n;
vector <ll> to[N];
vector <ll> f[N];
vector <ll> mul;
ll dow[N];
ll sz[N];
ll p[N];
void clear(){
    rep(i, 1, n){
        to[i].clear();f[i].clear();p[i]=0;
    }
}
ll power(ll u, ll t){
    ll res=1;
    while(t){
        if(t&1)(res*=u)%=MOD;
        t>>=1;
        (u*=u)%=MOD;
    }
    return res;
}
// ll ny(ll a){
    // return power(a, MOD-2);
// }
ll ny[N];
void multiply(vector <ll> &a, vector <ll> &b){
    vector <ll> c(a);
    a.resize(c.size()+b.size()-1);fill(a.begin(), a.end(), 0);
    // rep(i, 0, (ll)a.size()-1){
    //     cout << a[i] << '~';
    // }
    // cout << endl;
    rep(i, 0, (ll)c.size()-1){
        rep(j, 0, (ll)b.size()-1){
            a[i+j]+=c[i]*b[j];a[i+j]%=MOD;
        }
    }
}
void dfs(ll u, ll fa){
    dow[u]=0;
    sz[u]=1;
    for(ll v:to[u])if(v!=fa){
        dfs(v, u);
        dow[u]=max(dow[u], dow[v]);
        sz[u]+=sz[v];
    }
    dow[u]++;
    f[u].resize(dow[u]+1);fill(f[u].begin(), f[u].end(), 0);
    if(sz[u]==1){
        f[u][1]=1;        
        // if(u==3){
        //     cout << f[u][0] << '!' << f[u][1] << endl;
        // }
        return;
    }
    for(ll s:to[u])if(s!=fa){
        mul.clear();mul.emplace_back(1);
        for(ll m:to[u])if(m!=fa&&m!=s){
            multiply(mul, f[m]);
        }
        // if(s==2){
        //     cout << mul[0] << ' ' << mul[1] << endl;
        // }
        rep(j, 2, dow[s]+1){
            rep(a, 0, (ll)mul.size()-1){
                ll ad=((j-1)*f[s][j-1]%MOD*ny[a+j-1]%MOD*mul[a]%MOD);
                f[u][j]+=ad;
                f[u][j]%=MOD;
                // cout << u << ' ' << s << ' ' << j << ' ' << a << ' ' << ad << endl;
                p[s]+=ad;p[s]%=MOD;
            }
        }
    }
}
int main(){
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    cin >> C >> T;
    rep(i, 1, 5000){
        ny[i]=power(i, MOD-2);
    }
    while(T--){
        cin >> n;
        rep(i, 1, n-1){
            ll u, v;cin >> u >> v;
            to[u].emplace_back(v);to[v].emplace_back(u);
        }
        dfs(1, 0);
        ll ans=0;
        rep(i, 2, n){
            ans+=sz[i]*(1-p[i]);ans%=MOD;
        }
        ans=(ans%MOD+MOD)%MOD;
        cout << ans << endl;
        clear();
    }
    // cout << clock()/(double)CLOCKS_PER_SEC << endl;
    return 0;
}//老老实实备考中科大去吧，到时候入围考没过就搞笑了

//???神秘O(n^3)数据最大的点跑出来4s？
//???稍微优化以下常数直接跑进0.3s？？？
//大样例太水还是我计算复杂度算错了？？？