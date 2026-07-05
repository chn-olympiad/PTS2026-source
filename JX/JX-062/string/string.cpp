// JXOI 2026 Day1 RP++!!
#include <bits/stdc++.h>

#define mem(a, b) memset(a, b, sizeof a)
#define int long long
#define fi first
#define se second
#define LL long long
#define pb push_back
#define eb emplace_back
#define PII pair<int, int>
#define PDD pair<double, double>
#define IO ios::sync_with_stdio(false), cin.tie(0), cout.tie(0)
#define ull unsigned long long

using namespace std;

const double eps = 1e-8;
const int N = 1005, M = 500005, INF = 0x3f3f3f3f;
const int Mod = 998244353;

int cas, T;
int n, k;
char ch[N];
int a[N];
int p[N];
int L;

inline bool check() {
    bool flag = 0;
    for (int i = 1; i <= L - n + 1; i++) {
        bool res = 1;
        for (int j = i; j <= i + n - 1; j++) if (p[j] != a[j - i + 1]) res = 0;
        flag |= res;
    } 
    return flag;
}

inline bool compare(int l, int r) {
    for (int i = 1; i <= min(n, r - l + 1); i++)
        if (a[i] < p[l + i - 1]) return 0;
        else if (a[i] > p[l + i - 1]) return 1;
    
    if (r - l + 1 < n) return 1;
    else return 0;
}

inline int get() {
    int res = 0;
    for (int i = 1; i <= L; i++)
        for (int j = i; j <= L; j++) {
            if (compare(i, j)) res++;
        }
    return res;
}

inline void Solve1() {
    for (int len = 1; len <= 15; len++) {
        if (len < n) continue;
        L = len;
        for (int state = 0; state < (1 << len); state++) {
            for (int i = 1; i <= len; i++) p[i] = (state >> (i - 1)) & 1;
            // cout << "CHECKING: ";
            // for (int i = 1; i <= len; i++) cout << p[i];
            // cout << '\n';
            if (!check()) continue;
            int have = get();

            if (have == k) {
                for (int j = 1; j <= len; j++) cout << p[j];
                cout << '\n';
                return ;
            }
        }
    }
    cout << "Impossible" << '\n';
    return ;
}

inline void Solve2() {
    int nowhave = n * (n + 1) / 2 - 1;
    if (k < nowhave) cout << "Impossible" << '\n';
    else if (k == nowhave) {
        for (int i = 1; i <= n; i++) cout << a[i];
        cout << '\n';
    }
    else {
        k -= nowhave;
        for (int i = 1; i <= n; i++) cout << a[i];
        int prevlen = 0;
        string ans = "";
        string tmp;
        int len = INF, tlen = 0;
        while (k >= n - 1) {
            int sss = k;
            tmp = "";
            tlen = 0;
            while (sss) {
                tmp = tmp + '1';
                tlen++;
                int now = 1;
                while (sss >= now) sss -= now, tmp = tmp + '0', tlen++, now++, now = min(now, n - 1);
            }
            if (tlen + prevlen < len) ans = tmp, len = tlen + prevlen;
            k -= (n - 1), prevlen++;
        }
        tmp = "", tlen = 0;
        int sss = k;
        while (sss) {
            tmp = tmp + '1';
            tlen++;
            int now = 1;
            while (sss >= now) sss -= now, tmp = tmp + '0', tlen++, now++, now = min(now, n - 1);
        }
        if (tlen + prevlen < len) ans = tmp, len = tlen + prevlen;

        if (!k) len = min(len, prevlen);
        
        int flen = ans.size();
        for (int i = 1; i <= len - flen; i++) cout << 0;
        cout << ans;

        cout << '\n';
    }
    return ;
}

inline void Solve() {
    cin >> n >> k;
    for (int i = 1; i <= n; i++) cin >> ch[i];
    for (int i = 1; i <= n; i++) a[i] = ch[i] - '0';
    // cout << "OK" << '\n';

    if (cas <= 3) Solve1();
    if (cas >= 4 && cas <= 6) Solve2();
}

signed main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    IO;
    cin >> cas >> T;
    while (T--) Solve();
    return 0;
}
/*
4 5
7 2000
0000000
46 964
0000000000000000000000000000000000000000000000
6 2000
000000
47 296
00000000000000000000000000000000000000000000000
46 459
0000000000000000000000000000000000000000000000
*/

// Where All Miracles Begin