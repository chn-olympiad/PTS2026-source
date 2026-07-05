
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

const int maxn = 2e2 + 10;
const int maxk = 2e4 + 10;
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
int n, k;
string s;

void solveA() {
    rep(m, n, 15) {
        rep(S, 0, (1 << m) - 1) {
            string t;
            rep(i, 0, m - 1) t += (char) ('0' + (S >> i & 1));
            int cnt = 0, fl = 0;
            rep(i, 0, m - 1) {
                string qaq;
                rep(j, i, m - 1) {
                    qaq += t[j];
                    if (qaq < s) ++cnt;
                    else if (qaq == s) fl = 1;
                    if (cnt > k) break;
                }
                if (cnt > k) break;
            }
            if (fl && cnt == k) {
                cout << t << endl;
                return;
            }
        }
    }
    puts("Impossible");
}

int f[maxk], pre[maxk], lst[maxk];

void solveB() {
    if (n == 1) {
        if (!k) puts("0");
        else puts("Impossible");
        return;
    }
    if (n * (n + 1) / 2 - 1 > k) {
        puts("Impossible");
        return;
    }
    vector<pii> a;
    rep(m, 1, n - 1) a.push_back({m * (m + 1) / 2, m + 1});
    for (int m = n; ; ++m) {
        int x = (m + 1) * (n - 1) - n * (n - 1) / 2;
        if (x > k) break;
        a.push_back({x, m + 1});
    }
    memset(f, 0x3f, sizeof(f));
    f[0] = 0;
    for (auto i : a) {
        int v = i.fs, w = i.sc;
        rep(j, v, k) {
            if (f[j - v] + w < f[j]) {
                f[j] = f[j - v] + w;
                pre[j] = w;
                lst[j] = v;
            }
        }
    }
    int pos = k;
    while (pos) {
        rep(j, 1, pre[pos] - 1) pc('0');
        pos -= lst[pos];
        if (pos) pc('1');
    }
    pc('\n');
}

void solveC() {

}

void fake_main() {
    n = read(), k = read();
    cin >> s;
    if (Tid <= 3) {
        solveA();
    } else if (Tid <= 6) {
        solveB();
    } else if (Tid <= 9) {
        //solveC();
    } else if (Tid <= 12) {
        //solveD();
    }
}

signed main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    Tid = read();
    int T = multidata ? read() : 1;
    while (T--) fake_main();
    return 0;
}
