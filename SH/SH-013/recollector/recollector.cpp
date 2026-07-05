#include <bits/stdc++.h>
using namespace std;

const int N = 5010;
int c, T, n;
vector<int> g[N];
typedef long long ll;
const ll P = 998244353;
int p[N][N];
ll ans = 0;
ll inv[N];
int mxd[N], siz[N];

ll qp(ll x, ll y){
    ll ans = 1;
    while(y){
        if(y & 1){
            ans = ans * x % P;
        }
        x = x * x % P;
        y >>= 1;
    }
    return ans;
}
ll juanj[N], tmp[N];

void dfs(int x, int fa){
    vector<int> ttmp;
    for(int i : g[x]){
        if(i != fa){
            ttmp.push_back(i);
        }
    }
    g[x].swap(ttmp);
    siz[x] = 1;
    if(!g[x].size()){
        p[x][0] = 1;
        mxd[x] = 0;
        return;
    }
    int sum = 0;
    for(int i : g[x]){
        dfs(i, x);
        mxd[x] = max(mxd[x], mxd[i] + 1);
        siz[x] += siz[i];
    }
    if(g[x].size() == 1){
        for(int j = 0; j < mxd[x]; ++ j){
            p[x][j+1] = p[g[x][0]][j];
        }
        return;
    }
    memset(juanj, 0, sizeof(juanj));
    juanj[0] = 1;
    for(int i : g[x]){
        memset(tmp, 0, sizeof(tmp));
        for(int a = 0; a <= sum; ++ a){
            for(int b = 1; b <= mxd[i] + 1; ++ b){
                tmp[a+b] = (tmp[a+b] + 1ll * juanj[a] * p[i][b-1]) % P;
            }
        }
        for(int a = 0; a <= sum + mxd[i] + 1; ++ a){
            juanj[a] = tmp[a];
            tmp[a] = 0;
        }
        sum += mxd[i] + 1;
    }
    for(int i = 0; i < g[x].size(); ++ i){
        int y = g[x][i];
        int md = 1;
        while(md <= mxd[y] + 1 && p[y][md-1] == 0) ++ md;
        if(md > mxd[y] + 1) continue;
        for(int a = 0; a <= sum - mxd[y] - 1; ++ a){
            tmp[a] = juanj[a+md];
            for(int b = md+1; b <= mxd[y] + 1 && b <= a+md; ++ b){
                tmp[a] = (tmp[a] + P - 1ll * tmp[a+md-b] * p[y][b-1] % P) % P;
            }
            tmp[a] = tmp[a] * qp(p[y][md-1], P-2) % P;
        }
        for(int j = 0; j <= mxd[y]; ++ j){
            for(int k = 0; k <= sum - mxd[y] - 1; ++ k){
                ans = (ans + 1ll * p[y][j] * tmp[k] % P * k % P * inv[j+1+k] % P * siz[y]) % P;
                p[x][j+1] = (p[x][j+1] + 1ll * p[y][j] * tmp[k] % P * (j + 1) % P * inv[j+1+k]) % P;
            }
        }
    }
}

int main(){
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    for(int i = 1; i <= 5000; ++ i){
        inv[i] = qp(i, P - 2);
    }
    scanf("%d%d", &c, &T);
    while(T --){
        scanf("%d", &n);
        for(int i = 1; i < n; ++ i){
            int u, v;
            scanf("%d%d", &u, &v);
            g[u].push_back(v);
            g[v].push_back(u);
        }
        ans = 0;
        dfs(1, 0);
        printf("%lld\n", ans);
        for(int i = 1; i <= n; ++ i){
            vector<int> ().swap(g[i]);
            mxd[i] = 0;
            for(int j = 0; j <= n; ++ j){
                p[i][j] = 0;
            }
        }
    }
    return 0;
}