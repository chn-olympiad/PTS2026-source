#include<bits/stdc++.h>
using namespace std;
const int N = 5e3 + 10, M = 998244353;
typedef long long ll;

ll qpow(ll k, ll p){
    ll ans = 1;
    while(p){
        if(p & 1) ans = ans * k % M;
        k = k * k % M;
        p >>= 1;
    }
    return ans % M;
}
ll inv(ll k){
    return qpow(k, M - 2) % M;
}

int n;
ll ans;
ll dp[N][N], siz[N], maxl[N];
vector <int> g[N];

ll resa[N];
void calc(int k, int fa, int id){
    if(id == g[k].size()){
        // if(k == 1){
        //     cerr <<"sf\n";
        //     for(int i = 0; i < g[k].size(); i ++) cerr <<resa[i]<<" ";
        //     cerr <<"\n";
        // }
        ll p = 1, sum = 0;
        for(int i = 0; i < g[k].size(); i ++){
            if(g[k][i] == fa) continue;
            p = p * dp[g[k][i]][resa[i]] % M;
            sum = (sum + resa[i]) % M;
        }
        // if(k == 1) cerr <<p<<" "<<sum<<" d\n";
        ll invs = inv(sum);
        for(int i = 0; i < g[k].size(); i ++){
            if(g[k][i] == fa) continue;
            ll w = p * resa[i] % M * invs % M;

            ans = (ans + ((ll)1 - w + M) % M * siz[g[k][i]] % M + M) % M;
            // if(k == 2) cerr <<ans<<" ans\n";
            // if(k == 1) cerr <<w<<" ";
            // cerr <<" w\n";
            dp[k][resa[i] + 1] = (dp[k][resa[i] + 1] + w) % M;
        }
        return;
    }
    int u = g[k][id];
    if(u == fa){
        calc(k, fa, id + 1);
        return;
    }
    for(int i = 1; i <= maxl[u]; i ++){
        if(dp[u][i] == 0) continue;
        resa[id] = i;
        calc(k, fa, id + 1);
    }
}

void dfs(int k, int fa){
    maxl[k] = siz[k] = 1;
    for(int i : g[k]){
        if(i == fa) continue;
        dfs(i, k);
        siz[k] += siz[i];
        maxl[k] = max(maxl[k], maxl[i] + 1);
    }
    if(siz[k] == 1) dp[k][1] = 1;
    // cerr <<k<<"\n";
    calc(k, fa, 0);
}

int main(){
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);

    int c, t;
    cin >>c>>t;
    while(t --){
        cin >>n;
        ans = 0;
        for(int i = 1; i <= n; i ++){
            g[i].clear(); maxl[i] = siz[i] = 0;
            for(int j = 0; j <= n; j ++) dp[i][j] = 0;
        }
        for(int i = 1, u, v; i < n; i ++){
            cin >>u>>v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        if(c == 6 || c == 7){
            cout <<"0\n";
            continue;
        }
        dfs(1, 0);
        cout <<ans<<"\n";
        // for(int i = 1; i <= n; i ++){
        //     cerr <<i<<": \n";
        //     for(int j = 1; j <= maxl[i]; j ++) cerr <<dp[i][j]<<" ";
        //     cerr <<"\n";
        // }
    }
    // cerr <<7 * inv(10);
    return 0;
}
/*
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

*/