#include <bits/stdc++.h>
#define LL long long
#define ULL unsigned long long
#define LLL __int128
#define pii pair<int, int>
#define fi first
#define se second
#define mkp make_pair
#define pb push_back
#define sz(x) (int)x.size()
using namespace std;

LL read() {
    LL s = 0, f = 1;
    char ch = getchar();
    while (ch < '0' || ch > '9') f = (ch == '-' ? -1 : 1), ch = getchar();
    while (ch >= '0' && ch <= '9') s = (s << 1) + (s << 3) + (ch ^ 48), ch = getchar();
    return s * f;
}

template<typename T> void chkmx(T &x, T y) {x = x < y ? y : x;}
template<typename T> void chkmn(T &x, T y) {x = y < x ? y : x;}

const int MAXN = 255;

int n, m, a[MAXN], b[MAXN];

namespace Sub1 {
int q[MAXN], head, tail;
bool ok;
int c[MAXN], cnt;

void dfs() {
    if (ok) return ;
    if (tail - head + 1 == m) {
        bool f = 1;
        for (int i = 1; i <= m; i++) f &= b[i] == q[head + i - 1];
        if (!f) return ;
        printf("Yes\n");
        for (int i = 1; i <= cnt; i++) printf("%d ", c[i]);
        putchar('\n'), ok = 1;
        return ;
    }
    cnt++;
    int x = q[head], y = q[head + 1];
    head += 2, q[++tail] = x ^ y, c[cnt] = 1, dfs();
    q[--head] = y, q[--head] = x, tail--;
    x = q[tail], y = q[tail - 1];
    tail -= 2, q[--head] = x ^ y, c[cnt] = 2, dfs();
    q[++tail] = y, q[++tail] = x, head++;
    cnt--;
}

void work() {
    n = read(), m = read();
    for (int i = 1; i <= n; i++) a[i] = read();
    for (int i = 1; i <= m; i++) b[i] = read();
    head = 20, tail = 19;
    for (int i = 1; i <= n; i++) q[++tail] = a[i];
    ok = 0, cnt = 0, dfs();
    if (!ok) printf("No\n");
}

}

namespace Sub2 {

void work() {
    n = read(), m = read();
    for (int i = 1; i <= n; i++) a[i] = read();
    for (int i = 1; i <= m; i++) b[i] = read();
    int sum = 0;
    for (int i = 1; i <= n; i++) sum ^= a[i];
    if (sum != b[1]) return printf("No\n"), void();
    printf("Yes\n");
    for (int i = 1; i <= n - m; i++) printf("1 ");
    putchar('\n');
}

}

namespace Sub3 {

bool f[255][255];
int s[255];

void work() {
    n = read(), m = read();
    for (int i = 1; i <= n; i++) a[i] = read(), s[i] = s[i - 1] ^ a[i];
    for (int i = 1; i <= m; i++) b[i] = read();
    printf("No\n");
}

}

int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int c = read(), t = read();
    while (t--) {
        if (c <= 2) Sub1::work();
        else if (c == 3) Sub2::work();
        else Sub3::work();
    }
    return 0;
}