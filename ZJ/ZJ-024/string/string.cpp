#include<bits/stdc++.h>
using namespace std;
#define int long long
#define P emplace_back
#define pii pair<int, int>
#define fi first
#define se second
#define rep(i, a, b) for(int i = (a); i <= (b); i++)
#define per(i, a, b) for(int i = (a); i >= (b); i--)
bool MBE;
namespace SOLVER {
const int N = 205, K = 3005;
int n, m, a[N], b[N], pos[N], to[N], val1[N], val2[N], val3[N]; string s; 
bitset<K> f[K + N][N][2]; vector<int> g[N][2], ans;
void MAIN() {
    cin >> n >> m >> s; rep(i, 1, n) a[i] = s[i - 1] - '0';
    rep(i, 0, n) pos[i] = to[i] = val1[i] = val2[i] = val3[i] = 0, g[i][0].clear(), g[i][1].clear(); 
    rep(i, 0, n + m) rep(j, 0, n) f[i][j][0].reset(), f[i][j][1].reset();
    rep(i, 0, n) {
        rep(j, 1, i) b[j] = a[j]; b[i + 1] = !a[i + 1]; int len = min(i + 1, n);
        if(i == n) val1[i] = 0, val2[i] = n - 1;
        else val1[i] = a[i + 1], val2[i] = !a[i + 1] * i;
        rep(j, 2, len + 1) {
            int p = -1; rep(k, j, len) if(b[k] != a[k - j + 1]) {p = k - j + 1; break;}
            if(p == -1) {pos[i] = j, to[i] = len - j + 1; break;} 
            val1[i] += a[p], val2[i] += !a[p] * (p - 1) - a[p] * (j - 1);
        }
        if(i == n && pos[i] == n + 1) to[i] = 0;
        rep(j, 0, 1) g[to[i]][j | (i == n)].P(i);
        rep(j, 1, i) {
            int fl = 0;
            rep(k, j, i) {
                if(!fl && a[k] > a[k - j + 1]) break;
                fl |= (a[k] < a[k - j + 1]), val3[i]++;
            }
        }
        val3[i] -= (i == n); if(val3[i] <= m) f[i][i][i != n][val3[i]] = 1;
        // cerr << i << ' ' << pos[i] << ' ' << to[i] << ' ' << val1[i] << ' ' << val2[i] << endl;
    }
    f[0][0][1][0] = 1; ans.clear();
    rep(i, 0, n + m) {
        per(j, n - 1, 0) rep(x, 0, 1) f[i][j][x] |= f[i][j + 1][x];
        if(f[i][0][0][m]) {
            int x = i, y = 0, z = 0, t = m;
            while(x) {
                // cerr << x << ' ' << y << ' ' << z << ' ' << t << endl;
                if(x <= n && x >= y && z == (x != n) && t == val3[x]) {
                    per(j, x, 1) ans.P(a[x - j + 1]); break;
                }
                int flag = 0; // assert(f[x][y][z][t] == 1);
                // cerr << x << ' ' << y << ' ' << z << ' ' << t << endl;
                rep(h, y, n) {
                    int ii = x - pos[h] + 1, val = val1[h] * x + val2[h];
                    // cerr << ii << ' ' << to[h] << ' ' << (z | (h == n)) << ' ' << t - val << endl;
                    if(ii >= 0 && val <= t && f[ii][to[h]][z | (h == n)][t - val]) {
                        per(j, x, ii + 1) ans.P(a[x - j + 1] ^ (x - j + 1 == h + 1));
                        x = ii, y = to[h], z |= (h == n), t -= val, flag = 1; break;
                    }
                }
                // assert(flag);
            }
            // for(int x : ans) cerr << x; cerr << endl;
            // int cnt = 0, fl = 0;
            // rep(r, 0, (int)ans.size() - 1) rep(l, 0, r) {
            //     int pos = 1; while(l + pos - 1 <= r && pos <= n && ans[l + pos - 1] == a[pos]) pos++;
            //     fl |= (l + pos - 1 > r && pos > n);
            //     cnt += (pos <= n && (l + pos - 1 > r || ans[l + pos - 1] < a[pos]));
            // }
            // cerr << cnt << ' ' << m << ' ' << ans.size() << endl;
            // assert(fl); assert(cnt == m);
            // cout << ans.size() << endl; return;
            for(int x : ans) cout << x; cout << endl; return;
        }
        rep(j, 0, n) rep(x, 0, 1) {
            for(int h : g[j][x]) {
                rep(y, (h == n ? 0 : x), x) {
                    int ii = i + pos[h] - 1, val = val1[h] * ii + val2[h];
                    if(ii <= n + m && val <= m) f[ii][h][y] |= f[i][j][x] << val;
                }
            }
        }
    }
    cout << "Impossible" << endl;
}
}
bool MED;
signed main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cin.tie(0), cout.tie(0), ios::sync_with_stdio(0);
    int id, T = 1; cin >> id >> T; while(T--) SOLVER::MAIN();
    cerr << (&MBE - &MED) / 1024 << " kb, " << clock() * 1000 / CLOCKS_PER_SEC << " ms" << endl;
} 
// 1101111111111110101111111011111110101111111
// 000000000000000000000000000000000000000110111111111111010111111101111111010111111111
// 0000000000000000000000000011100000000001101111111111110101111111011111110101111111110