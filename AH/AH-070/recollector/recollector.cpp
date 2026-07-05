#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 25;
const int MOD = 998244353;
int ysz, T, n;
ll ans, res, len[N];
bool ison[N], can;
vector <int> G[N];

ll qpow(ll a, ll b){
    ll res = 1;
    while(b){
        if(b & 1) res = res * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return res;
}
ll inv(ll a){
    return qpow(a, MOD - 2);
}
void dfs(int u, int f){
    bool fl = 0, son = 0;
    int mat = 0;
    ll sum = 0;
    for(int v : G[u]){
        if(v == f) continue;
        son = 1;
        if(ison[v]){
            mat = v;
            if(fl){
                can = 0;
                return;
            }
            else fl = 1;
        }
        dfs(v, u);
        sum = (sum + len[v]) % MOD;
        if(!can) return;
    }
    if(son && !fl){
        can = 0;
        return;
    }
    if(son) res = res * (len[mat] * inv(sum) % MOD) % MOD, len[u] += len[mat];
}
void dfs2(int u, int f, int cnt){
    res = (res + cnt) % MOD;
    for(int v : G[u]){
        if(v == f) continue;
        if(ison[v]) dfs2(v, u, cnt);
        else dfs2(v, u, cnt + 1);
    }
}

int main(){

	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
    ios :: sync_with_stdio(false);
    cin >> ysz >> T;
    while(T--){
        cin >> n;
        //cout << n << '\n';
        if(ysz <= 5){
            for(int i = 1, u, v; i < n; i++){
                cin >> u >> v;
                G[u].emplace_back(v);
                G[v].emplace_back(u);
            }
            int U = (1 << n) - 1;
            for(int S = 2; S <= U; S += 2){
				//cout << S << ' ';
                for(int j = 1; j < n; j++){
                    int tmp = ((S >> j) & 1);
                    ison[j + 1] = tmp;
                    len[j + 1] = 1;
                    //cout << ison[j + 1] << ' ';
                }
                //for(int j = 1; j < n; j++)
                    //cout << ison[j + 1] << ' ';
                res = 1, can = 1;
                //cout << '\n';
                dfs(1, 0);
                if(!can) continue;
                //cout << res << ' ';
                ll tmp = res;
                res = 0;
                dfs2(1, 0, 0);
                //cout << res << '\n';
                ans = (ans + res * tmp % MOD) % MOD;
            }
            cout << ans << '\n';
			ans = 0;
			for(int i = 1; i <= n; i++) G[i].clear();
			continue;
        }
        else{
            for(int i = 1, u, v; i < n; i++) cin >> u >> v;
            cout << 0 << '\n';
            continue;
        }
    }

    return 0;
}
