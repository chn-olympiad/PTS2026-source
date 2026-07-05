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
const int N = 55, M = 500005, INF = 0x3f3f3f3f;
const int Mod = 998244353;

int cas, T;
int n, m;
int a[N], b[N];

inline void Solve1() {
    if (n == m) {
        bool flag = 1;
        for (int i = 1; i <= n; i++)
            if (a[i] != b[i]) flag = 0;
        if (flag) cout << "Yes" << '\n' << '\n';
        else cout << "No" << '\n';
        return ;
    }
    else {
        int len = n - m;
        for (int state = 0; state < (1 << len); state++) {
            deque <int> q;
            for (int i = 1; i <= n; i++) q.push_back(a[i]);
            for (int i = 1; i <= len; i++)
                if (state >> (i - 1) & 1) {
                    int x = q.back();
                    q.pop_back();
                    int y = q.back();
                    q.pop_back();
                    int newnum = x ^ y;
                    q.push_front(newnum);
                } 
                else {
                    int x = q.front();
                    q.pop_front();
                    int y = q.front();
                    q.pop_front();
                    int newnum = x ^ y;
                    q.push_back(newnum);
                }
            
            int pos = 1;
            bool flag = 1;
            while (pos <= m) {
                int x = q.front();
                q.pop_front();
                if (x != b[pos]) flag = 0;
                pos++;
            }
            if (flag) {
                cout << "Yes" << '\n';
                for (int i = 1; i <= len; i++) 
                    if (state >> (i - 1) & 1) cout << 2 << " ";
                    else cout << 1 << " ";
                cout << '\n';
                return ;
            }
        }
    }
    cout << "No" << '\n';
    return ;
}

inline void Solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= m; i++) cin >> b[i];

    if (cas <= 2) Solve1();
    return ;
}

signed main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    cin >> cas >> T;
    while (T--) Solve();
    return 0;
}
/*
0 1
3 2
3 4 2
6 3
*/

// g++ night.cpp -o night.exe -std=gnu++14 -O2 -static
// Where All Miracles Begin