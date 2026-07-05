#include <bits/stdc++.h>
#define ll long long 
#define fi first
#define se second
#define PII pair<int, int>
#define PLL pair<ll, ll>
#define mk make_pair
#define INF 0x3f3f3f3f
#define INFx 0x3f3f3f3f3f3f3f3f
using namespace std;

int read(); // choose to use
void write(int x);

const int N = 210;

int n, k;
string s;

// subtask1 1 - 3 15pts
bool check(string t) {
    if (t.size() < s.size()) return false;
    for (int i = 0; i < t.size() - s.size() + 1; i ++) {
        if (t.substr(i, (int)s.size()) == s) return true;
    }
    return false;
}

void solve1() {
    for (int len = n; len <= 15; len ++) {
        for (int i = 0; i < (1 << len); i ++) {
            string t;
            for (int j = 0; j < len; j ++) {
                t += (i >> j & 1) ? "1" : "0";
            }

            if (!check(t)) continue;
            
            int cnt = 0;
            for (int l = 0; l < len; l ++) {
                for (int r = l; r < len; r ++) {
                    if (t.substr(l, r - l + 1) < s) cnt ++;
                    if (cnt > k) break;
                }
            }
            if (cnt == k) {
                cout << t << '\n'; return;
            } 
        }
    }
    cout << "Impossible" << '\n';
}

void solve() {
    cin >> n >> k;
    cin >> s;

    solve1();
}

int main() {
    // freopen("sample.in", "r", stdin);
    // freopen("sample.out", "w", stdout);
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

    int c, t;
    cin >> c >> t;
    while (t --) solve();

    return 0;
}

int read() {
    int x = 0, f = 1;
    char ch = getchar();
    while (ch < '0' || ch > '9') {
        if (ch == '-') f = -1;
        ch = getchar();
    }
    while ('0' <= ch && ch <= '9') {
        x = x * 10 + ch - '0';
        ch = getchar();
    }
    return x * f;
}

void write(int x) {
    if (x < 0) x = -x, putchar('-');
    if (x > 9) write(x / 10);
    putchar(x % 10 + '0');
}