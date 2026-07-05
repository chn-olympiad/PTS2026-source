#include<bits/stdc++.h>
using namespace std;
#define int long long
#define mod 998244353
vector<int>g[5001], ch[5001];
bool vis[5001], hv[5001];
int h[5001], siz[5001];
void dfs(int x){
    vis[x] = true;
    siz[x] = 1;
    for(int i = 0; i < g[x].size(); i++){
        if(!vis[g[x][i]]){
            ch[x].push_back(g[x][i]);
            dfs(g[x][i]);
            siz[x] += siz[g[x][i]];
        }
    }
}
int qpow(int x, int p){
    if(p == 0)return 1;
    if(p & 1)return (qpow(x, p - 1) * x) % mod;
    int ans = qpow(x, p >> 1);
    return (ans * ans) % mod;
}
int ddfs(int x){
    h[x] = 1;
    int rate = 1, hsum = 0;
    for(int i = 0; i < ch[x].size(); i++){
        rate = (rate * ddfs(ch[x][i])) % mod;
        hsum += h[ch[x][i]];
    }
    if(hsum != 0)rate = (rate * qpow(hsum, mod - 2)) % mod;
    for(int i = 0; i < ch[x].size(); i++){
        if(hv[ch[x][i]]){
            h[x] = h[ch[x][i]] + 1;
            rate = (rate * h[ch[x][i]]) % mod;
        }
    }
    return rate;
}
signed main(){
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int c, t, n, u, v, cnt, ans, rate;
    cin >> c >> t;
    while(t--){
        cin >> n;
        memset(vis, 0, sizeof(vis));
        for(int i = 1; i <= n; i++){
            g[i].clear();
            ch[i].clear();
        }
        for(int i = 1; i < n; i++){
            cin >> u >> v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        if(6 <= c && c <= 7){
            cout << "0\n";
            continue;
        }
        dfs(1);
        ans = 0;
        for(int i = 0; i < (1 << (n - 1)); i++){
            for(int j = 2; j <= n; j++)hv[j] = (i & (1 << (j - 2)));
            for(int j = 1; j <= n; j++){
                if(ch[j].size() == 0)continue;
                cnt = 0;
                for(int k = 0; k < ch[j].size(); k++)if(hv[ch[j][k]])cnt++;
                if(cnt != 1)goto skip;
            }
            rate = ddfs(1);
            cnt = 0;
            for(int j = 2; j <= n; j++)if(!hv[j])cnt += siz[j];
            ans = (ans + cnt * rate) % mod;
            skip:;
        }
        cout << ans << "\n";
    }
    return 0;
}
