#include <bits/stdc++.h>
#define int long long
#define rep(i, l, r) for (int i = (l); i <= (r); ++i)
#define per(i, r, l) for (int i = (r); i >= (l); --i)
#define fs first
#define sc second
#define ls (u << 1)
#define rs (u << 1 | 1)
#define mid ((l + r) >> 1)
#define lc ls, l, mid
#define rc rs, mid + 1, r
#define gc getchar
#define pc putchar

using namespace std;
using pii = pair<int, int>;

const int maxn = 1e3 + 10;
const bool multidata = 1;

template<typename T = int>
T read() {
    T x = 0; int f = 1;
    char c = gc();
    while (c < '0' || c > '9') {
        if (c == '-') f = -f;
        c = gc();
    }
    while (c >= '0' && c <= '9') {
        x = x * 10 + c - '0';
        c = gc();
    }
    return x * f;
}

template<typename T = int>
void write(T x) {
    if (x < 0) pc('-'), x = -x;
    if (x >= 10) write(x / 10);
    pc(x % 10 + '0');
}

int Tid;
int n, m;
int a[maxn], b[maxn], s[maxn];
int f[maxn][maxn];

void fake_main() {
    n = read(), m = read();
    int x = 0;
    rep(i, 1, n) a[i] = read(), x ^= a[i];
    rep(i, 1, m) b[i] = read(), x ^= b[i];
    if (x) return void (puts("No"));
    if (m == 1) {
        puts("Yes");
        rep(i, 1, n - m) pc('1'), pc(' '); pc('\n');
        return;
    }
    if (n <= 16) {
        rep(S, 0, (1 << n - m) - 1) {
            deque<int> q;
            rep(i, 1, n) q.push_back(a[i]);
            rep(i, 0, n - m - 1) {
                if (S >> i & 1) {
                    int x = 0;
                    x ^= q.back(), q.pop_back();
                    x ^= q.back(), q.pop_back();
                    q.push_front(x);
                } else {
                    int x = 0;
                    x ^= q.front(), q.pop_front();
                    x ^= q.front(), q.pop_front();
                    q.push_back(x);
                }
            }
            bool fl = 1;
            per(i, m, 1) {
                if (b[i] != q.back()) {
                    fl = 0;
                    break;
                }
                q.pop_back();
            }
            if (fl) {
                puts("Yes");
                rep(i, 0, n - m - 1) write((S >> i & 1) + 1), pc(' '); pc('\n');
                return;
            }
        }
        puts("No");
        return;
    }
    vector<int> op;
    int p = n, sum = 0;
    per(i, m, 1) {
        int x = a[p--], fl = 0;
        if (p + 1 != i) fl = 1;
        else {
            rep(j, 1, i) if (a[j] != b[j]) fl = 1;
        }
        int cnt = 0;
        while (p >= 3 && x != b[i] || fl) {
            ++cnt;
            x ^= a[p--], x ^= a[p--], x ^= a[p--];
            fl = 0;
        }
        if (x != b[i]) return void (puts("No"));
        if (cnt) {
            rep(i, 1, cnt - 1) op.push_back(2), op.push_back(2), op.push_back(1);
            op.push_back(2), op.push_back(2), ++sum;
        }
    }
    rep(i, 1, sum) op.push_back(1);
    puts("Yes");
    for (int i : op) write(i), pc(' '); pc('\n');
    return;
}

signed main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    Tid = read();
    int T = multidata ? read() : 1;
    while (T--) fake_main();
    return 0;
}
/*

*/
