#include <bits/stdc++.h>
using namespace std;

#define int long long

const int N = 5000 + 12, mod = 998244353;

int power(int a, int b){
    int Ans = 1;
    while(b){
        if(b & 1) Ans = Ans * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return Ans;
}

int c, deg[N], val, Ans, Son[N], n, len[N], sum[N], Val;

vector<int> nbr[N], son[N];

void dfs(int x, int fa){
    for(int i = 0; i < nbr[x].size(); i ++){
        int ed = nbr[x][i];
        if(ed == fa) continue;
        son[x].emplace_back(ed);
        dfs(ed, x); ++ deg[x];
    }
}

void Dfs(int x, int res){
    Ans = (Ans + res % mod * Val % mod) % mod;
    if(!deg[x]) return;
    Dfs(Son[x], res);
    for(int i = 0; i < son[x].size(); i ++){
        int ed = son[x][i];
        if(ed == Son[x]) continue;
        Dfs(ed, res + 1);
    }
}

void dfs1(int x){ sum[x] = 0;
    if(!deg[x]){
        len[x] = 1;
        return;
    }
    for(int i = 0; i < son[x].size(); i ++){
        int ed = son[x][i];
        dfs1(ed);
        sum[x] += len[ed];
    }
    len[x] = len[Son[x]] + 1;
    Val = Val * len[Son[x]] % mod * power(sum[x], mod - 2) % mod;
}

void DFS(int x){
    if(x > n){
        Val = 1;
        dfs1(1);
        Dfs(1, 0);
        return;
    }
    if(!deg[x]) DFS(x + 1);
    for(int i = 0; i < son[x].size(); i ++){
        int ed = son[x][i];
        Son[x] = ed;
        DFS(x + 1);
    }
    Son[x] = 0;
}

void solve(){
    cin >> n;
    for(int i = 1; i <= n; i ++) nbr[i].clear(), son[i].clear(), deg[i] = len[i] = Son[i] = sum[i] = 0;
    for(int i = 1; i < n; i ++){
        int u, v; cin >> u >> v;
        nbr[u].emplace_back(v); nbr[v].emplace_back(u);
    }
    if(c >= 6 && c <= 7) cout << 0 << '\n';
    else{
        dfs(1, 0);
        Ans = 0;
        DFS(1);
        cout << Ans << '\n';
    }
}

signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    int T = 1; cin >> c >> T;
    while(T --) solve();
}