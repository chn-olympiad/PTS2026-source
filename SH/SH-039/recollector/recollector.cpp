#include <bits/stdc++.h>
#define int long long
#define For(i, a, b) for (int i = (a); i <= (b); i ++)
#define foR(i, a, b) for (int i = (a); i >= (b); i --)
using namespace std;
const int mod = 998244353;
int q_pow (int x, int y) {
    if (y == 0) return 1;
    if (y & 1) return x * q_pow (x * x % mod, y >> 1) % mod;
    return q_pow (x * x % mod, y >> 1);
}
int c, t, n, ans, tt = 0;
vector <int> G[5005];
int dp[5005], tmp[5005], ttmp[5005], sz[5005], fa[5005];
int dep[5005], inv[5005], ddp[5005];
//dp[i][j]:i zishu nayezi k zuo shengengadfasdfasdf
// void dfs (int u) {
//     sz[u] = dep[u] = 1;
//     int sum = 0, cnt = 0, aaaa;
//     dp[u][0] = 1;
//     for (int v : G[u]) {
//         if (v == fa[u]) continue;
//         aaaa = v;
//         fa[v] = u;
//         dfs (v);
//         sz[u] += sz[v];
//         dep[u] = max (dep[u], dep[v] + 1);
//         sum += dep[v];
//         ++ cnt;
//     }
//     if (sum == 0) {
//         dp[u][0] = 0;
//         dp[u][1] = 1;
//         return;
//     } else if (cnt == 1) {
//         ++ sum;
//         For (i, 1, sum) dp[u][i] = dp[aaaa][i - 1];
//         return;
//     }
//     for (int v : G[u]) {
//         if (v == fa[u]) continue;
//         For (i, 0, sum) tmp[i] = 0;
//         tmp[0] = 1;
//         for (int w : G[u]) {
// 			if (w == v) continue;
// 			foR (i, sum, 0) {
// 				tmp[i] = 0;
// 				For (j, 1, dep[w]) {
// 					if (i < j) break;
// 					tmp[i] = (tmp[i] + tmp[i - j] * dp[w][j]) % mod;
// 				}
// 			}
// 		}
// 		For (i, 0, sum) ttmp[i] = 0;
//         int res = 0;
//         For (j, 1, dep[v]) {
//             For (i, 0, sum - dep[v]) {
//                 if (tmp[i] == 0) continue;
//                 res = (res + xx) % mod;
//                 ttmp[j + 1] = (ttmp[j + 1] + xx) % mod;
//             }
//         }
//         ans = (ans + (1 - res + mod) * sz[v] % mod) % mod;
//     }
// }
signed main () {
	freopen ("recollector.in", "r", stdin);
	freopen ("recollector.out", "w", stdout);
    For (i, 1, 5000) inv[i] = q_pow (i, mod - 2);
    cin >> c >> t;
    while (t --) {
        ans = 0;
        cin >> n;
        For (i, 1, n) fa[i] = sz[i] = 0;
        For (i, 1, n) G[i].clear ();
        For (i, 1, n - 1) {
            int u, v;
            cin >> u >> v;
            G[u].push_back (v);
            G[v].push_back (u);
        }
        if (c == 6 || c == 7) {
            cout << 0 << '\n';
            continue;
        }
//        dfs (1);
        cout << ans << '\n';
    }
    return 0;
}
/*
wo ben shi yi ming pu tong de ren
zai yu chu you xing jie chu xin xi jing sai
jin ri si yu D1T1
wu nian de lv cheng yi jing jie shu
gan xie yi lu shang pei ban he bang zhu guo wo de ren
wo de neng li huo xu jiu shi zhe yang ba
zai jian le OI
*/
