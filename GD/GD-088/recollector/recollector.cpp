#include <bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 5000 + 20;
const int mod = 998244353;

int n;

vector < int > e[N];

int f[N][N], mxd[N], sz[N];

void dfs1 (int p, int fa) {
    mxd[p] = 1; sz[p] = 1;
    for (auto t : e[p]) {
        if (t == fa) continue;
        dfs1 (t, p);
        sz[p] += sz[t];
        mxd[p] = max (mxd[p], mxd[t] + 1);
    }
    for (int d = 0 ; d <= mxd[p] ; d ++)
    	f[p][d] = 0;
}

int qp (int a, int b) {
    int ans = 1;
    while (b) {
        if (b & 1) ans = 1ll * ans * a % mod;
        a = 1ll * a * a % mod;
        b >>= 1;
    }

    return ans;
}

int inv (int p) { return qp (p, mod - 2); }

int tmp[N][2];

int ans = 0;

void dfs (int p, int fa) {

    if (e[p].size () == 1 && p != 1) { f[p][1] = 1; return; }

    for (auto t : e[p]) {
        if (t == fa) continue;
        dfs (t, p);
    }

    for (auto h : e[p]) { 

        if (h == fa) continue;

        int mx = 0, now = 1;

        tmp[0][now ^ 1] = 1;

        for (auto t : e[p]) {
            if (t == h || t == fa) continue;

			now ^= 1;
	        for (int i = 1 ; i <= mx ; i ++) tmp[i][now ^ 1] = 0;
	        
            for (int i = mx ; i >= 0 ; i --)
                for (int d = 1 ; d <= mxd[t] ; d ++)
                    tmp[i + d][now ^ 1] = (1ll * tmp[i][now] * f[t][d] + tmp[i + d][now ^ 1]) % mod,
                    mx = max (mx, i + d),
                    
            tmp[0][now ^ 1] = 0;
        }

        int ph = 0;

        for (int len = 1 ; len <= mxd[h] ; len ++) {
            for (int d = 0 ; d <= mx ; d ++) {
                int nh = 1ll * tmp[d][now ^ 1] * inv (d + len) % mod * len % mod * f[h][len] % mod;
                
                f[p][len + 1] = (nh + f[p][len + 1]) % mod;
                ph = (ph + nh) % mod;
            }
        }    

        // cout << ph << ' ' << (1 - ph + mod) << ' ' << sz[h] << '\n';

        ans = (ans + 1ll * (1 - ph + mod) * sz[h]) % mod;

        for (int i = 1 ; i <= mx ; i ++) tmp[i][now] = tmp[i][now ^ 1] = 0;
    }
}

int c;

void solve () {
    cin >> n; ans = 0;

    for (int i = 1 ; i <= n ; i ++) e[i].clear();

    for (int i = 1, f, t ; i < n ; i ++) 
        cin >> f >> t, e[f].push_back (t), e[t].push_back (f);

    dfs1 (1, 0);

    dfs (1, 0);

    cout << ans << '\n';
}

signed main () {
    ios :: sync_with_stdio (false);
    cin.tie (0), cout.tie (0);

    freopen ("recollector.in", "r", stdin);
    freopen ("recollector.out", "w", stdout);

    int t;
    cin >> c >> t;
    while (t --) solve ();
}
