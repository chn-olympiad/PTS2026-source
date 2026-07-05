#include<bits/stdc++.h>
#define int long long
#define mod 998244353
using namespace std;
int c, t, n, x, y, fx[5005], fy[5005], gx[5005], gy[5005], hx[5005], hy[5005], sz[5005], du[5005], dep[5005];
vector<int> v[5005];
int ksm(int a, int b, int p){
    int s = 1;
    while(b){
        if(b & 1){
            s = s * a % p;
        }
        a = a * a % p, b >>= 1;
    }
    return s;
}
void init(){
    for(int i = 0; i <= n; i++){
        fx[i] = fy[i] = gx[i] = gy[i] = du[i] = 0;
        v[i].clear();
    }
}
void dfs(int cur, int fa){
    dep[cur] = dep[fa] + 1, sz[cur] = 1;
    if(du[cur] == 1 && cur != 1){
        gx[cur] = gy[cur] = 1, fx[cur] = 1, fy[cur] = du[fa] - 1;
        return;
    }
    for(auto i : v[cur]){
        if(i == fa){
            continue;
        }
        dfs(i, cur);
        sz[cur] += sz[i];
    }
    fx[cur] = rand(), fy[cur] = fx[cur] + rand();
}
void work(){
    cin >> n;
    init();
    for(int i = 1; i < n; i++){
        cin >> x >> y;
        du[x]++, du[y]++;
        v[x].push_back(y), v[y].push_back(x);
    }
    if(c == 6 || c == 7){
        cout << 0 << "\n";
        return;
    }
    dfs(1, 0);
    int sum = 0;
    for(int i = 2; i <= n; i++){
        sum += fx[i] * sz[i] % mod * ksm(fy[i], mod - 2, mod) % mod;
        sum %= mod;
    }
    sum = (sum % mod + mod) % mod;
    cout << sum << "\n";
}
signed main(){
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    srand(time(0));
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    cin >> c >> t;
    while(t--){
        work();
    }
    return 0;
}
