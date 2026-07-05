#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <queue>
#include <set>
#include <map>
#include <bitset>
#include <functional>
#include <numeric>
#include <ctime>
#include <chrono>
#include <random>
#include <cassert>

typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef double lf;

namespace FastIO
{
    const int MAXSIZE = 1 << 20;
    char buf[MAXSIZE], *p1, *p2;
    #define gc (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, MAXSIZE, stdin), p1 == p2) ? EOF : *p1++)
    template <typename T> inline void read(T &x)
    {
        x = 0; char ch = gc; bool f = 0;
        while (ch < '0' || ch > '9') { if (ch == '-') f = 1; ch = gc; }
        while (ch >= '0' && ch <= '9') x = x * 10 + (ch ^ 48), ch = gc;
        if (f) x = -x;
    }
} using FastIO::read;

using namespace std;

const int MAXN = 210, MAXM = 3010, MAXA = 2e6 + 10;

int n, m;
char s[MAXN];

int nxt[MAXN], z[MAXN];

pair <int, int> g[MAXN][2]; int to[MAXN][2], h[MAXN];
inline void add(pair <int, int> &x, const pair <int, int> &y) { x.first += y.first, x.second += y.second; }
inline pair <int, int> calc(int i, int j, bool o)
{
    int len = min(j - i + 1, z[i]);
    if (len >= n) return {0, n - 1};
    if ((i + len <= j ? s[i + len] : o + '0') > s[1 + len]) return {0, len};
    return {1, -i + 1};
}

const int inf = 0x3f3f3f3f;
int f[MAXM][85][MAXN][2]; int pre[MAXM][85][MAXN][2];
bool P[MAXM][85][MAXN][2];

inline void chkmin(int kk, int jj, int ii, int pp, int k, int j, int i, int p, int o)
{
    if (f[kk][jj][ii][pp] > f[k][j][i][p] + 1) f[kk][jj][ii][pp] = f[k][j][i][p] + 1, pre[kk][jj][ii][pp] = o, P[kk][jj][ii][pp] = p;
}

int main()
{
    // int start = clock();
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(0), cin.tie(0);
    memset(f, 0x3f, sizeof(f));
    int cid, T; cin >> cid >> T;
    while (T--)
    {
        cin >> n >> m >> s + 1;
        for (int i = 2, j = 0; i <= n; i++)
        {
            while (j && s[j + 1] != s[i]) j = nxt[j];
            if (s[j + 1] == s[i]) j++;
            nxt[i] = j;
        }
        z[1] = n, z[n + 1] = 0;
        for (int i = 2, l = 0, r = 0; i <= n; i++)
        {
            z[i] = (i > r ? 0 : min(z[i - l + 1], r - i + 1));
            while (i + z[i] <= n && s[i + z[i]] == s[1 + z[i]]) z[i]++;
            if (i + z[i] - 1 > r) l = i, r = i + z[i] - 1;
        }
        for (int i = 0; i <= n; i++)
            for (int o = 0; o < 2; o++)
            {
                int k = i;
                while (k && (k == n || s[k + 1] - '0' != o)) k = nxt[k];
                if (s[k + 1] - '0' == o) k++;
                to[i][o] = k, g[i][o] = {0, 0};
                for (int j = 1; j <= i + 1 - k; j++) add(g[i][o], calc(j, i, o));
                // cout << i << ' ' << o << ' ' << to[i][o] << ' ' << g[i][o].first << ' ' << g[i][o].second << '\n';
            }
        for (int i = 0; i <= n; i++)
        {
            h[i] = 0;
            for (int j = 1; j <= i; j++)
            {
                auto cur = calc(j, i, 0);
                h[i] += cur.second + cur.first * i;
            }
        }
        int mxj = 0, ans = inf, ak = -1, aj = -1, ai = -1;
        f[0][0][0][0] = 0;
        for (int k = 0; k <= m; k++)
            for (int j = 0; j <= mxj; j++)
                for (int i = 0; i <= n; i++) for (int p = 0; p < 2; p++) if (f[k][j][i][p] < inf)
                {
                    for (int o = 0; o < 2; o++)
                    {
                        int ii = to[i][o], cur = j + g[i][o].second + g[i][o].first * (i + 1);
                        int jj = j + g[i][o].first; mxj = max(mxj, jj);
                        int pp = p | (ii == n);
                        if (!cur && i == ii && j == jj && p == pp) continue;
                        // cout << "trans " << k << ' ' << j << ' ' << i << ' ' << p << " -> " << k + cur << ' ' << jj << ' ' << ii << ' ' << pp << " by " << o << '\n';
                        if (k + cur <= m) chkmin(k + cur, jj, ii, pp, k, j, i, p, (o ? (i + 1) : -(i + 1)));
                    }
                    if (p && k + h[i] == m && ans > f[k][j][i][p])
                    {
                        ans = f[k][j][i][p];
                        ak = k, aj = j, ai = i;
                    }
                }
        if (ans == inf) cout << "Impossible\n";
        else
        {
            vector <char> ans;
            int ap = 1;
            while (ak || aj || ai)
            {
                int o = (pre[ak][aj][ai][ap] > 0), i = abs(pre[ak][aj][ai][ap]) - 1;
                int j = aj - g[i][o].first, k = ak - j - g[i][o].second - g[i][o].first * (i + 1), p = P[ak][aj][ai][ap];
                ans.push_back(o + '0');
                ak = k, aj = j, ai = i, ap = p;
            }
            for (int i = ans.size() - 1; ~i; i--) cout << ans[i]; cout << '\n';
        }
        for (int k = 0; k <= m; k++)
            for (int j = 0; j <= mxj; j++)
                for (int i = 0; i <= n; i++)
                    for (int p = 0; p < 2; p++)
                        f[k][j][i][p] = inf, pre[k][j][i][p] = 0;
    }
    // cerr << 1.0 * (clock() - start) / CLOCKS_PER_SEC << '\n';
    return 0;
}