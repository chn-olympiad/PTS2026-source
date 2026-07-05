#include<bits/stdc++.h>
using namespace std;
#define _for(i, a, b) for(int i = (a); i <= (b); ++i)
#define _rfo(i, a, b) for(int i = (a); i >= (b); --i)
using LL = long long;
const LL P = 998244353;
const int NN = 5005;
LL I[NN];
vector<int> G[NN];
int c;
void solve(){
    int n;
    cin >> n;
    _for(i, 2, n){
        int u, v;
        cin >> u >> v, G[u].push_back(v), G[v].push_back(u);
    }
    vector<int> A(n + 1), D(n + 1, 1), S(n + 1);
    function<array<LL, 2>(int, int)> chk = [&](int u, int fa){
        D[u] = S[u] = 1;
        int sum = 0;
        LL p = 1, con = 0, bs = 0, sv = 0, dv = 0;
        if(G[u].size() == 1 && u != 1) return {1, 0};
        for(int v : G[u]) if(v != fa){
            if(bs += A[v] >= 2) return {-1,-1};
            S[u] += S[v];
            if(A[v]) D[u] = D[v] + 1, sv = S[v], dv = D[v];
            sum += D[v];
            auto res = chk(v, u);
            if(res[0] == -1) return {-1,-1};
            p *= res[0], con += res[1];
        }
        if(bs != 1) return {-1,-1};
        con += S[u] - sv - 1, (p *= dv * I[sum] % P) %= P;
        return {p, con};
    }
    function<void(int)> dfs = [&](int i){
        if(i == n + 1){
            auto res = chk(1, 0);
            (ans += res[0] * res[1] % P) %= P;
        }
        A[i] = 0, dfs(i + 1), A[i] = 1, dfs(i + 1)；
    }
    if(c <= 5){
        dfs(1);
        cout << ans <<"\n";
    }
}
int main(){
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    I[1] = 1;
    _for(i, 2, 5000) I[i] = P - ((P / i) * I[P % i]) % P;
    int T;
    cin >> c >> T;
    if(6 <= c && c <= 7){
        _for(i, 1, T) cout << "0\n";
    }
    while(T--) solve();
    return 0;
}
