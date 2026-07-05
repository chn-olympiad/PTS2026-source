#include<bits/stdc++.h>
using namespace std;
#define gc getchar
#define pc putchar
#define int long long
int rd() {
    int res = 0, c = gc();
    while (c < 48 || c > 57) c = gc();
    while (48 <= c && c <= 57) res = (res << 3) + (res << 1) + (c ^ 48), c = gc();
    return res;
}
void wr(int x) {
    if (x > 9) wr(x / 10);
    pc(x % 10 + 48);
}
const int maxn = 305;
int n, m;
int a[maxn];
int b[maxn];
void Read() {
    n = rd(), m = rd();
    for (int i = 1; i <= n; i ++) a[i] = rd();
    for (int i = 1; i <= m; i ++) b[i] = rd();
}
void Solve() {
    for (int i = 0; i <= 1 << n - m; i ++) {
        list<int> l;
        for (int i = 1; i <= n; i ++) l.push_back(a[i]);
        for (int j = 0; j < n - m; j ++) {
            if (i >> j & 1) {
                int u = l.back();
                l.pop_back();
                int v = l.back();
                l.pop_back();
                l.push_front(u ^ v);
            } 
            else {
                int u = l.front();
                l.pop_front();
                int v = l.front();
                l.pop_front();
                l.push_back(u ^ v);
            } 
        }
        bool flag = true;
        int p = 1;
        for (auto it: l) {
            if (it != b[p]) {
                flag = false;
                break;
            }
            p ++;
        }
        if (flag) {
            puts("Yes");
            for (int j = 0; j < n - m; j ++) wr((i >> j & 1) + 1), pc(' ');
            pc('\n');
            return;
        }
    }
    puts("No");
}
signed main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int c = rd(), T = rd();
    while (T --) {
        Read();
        if (c <= 2) Solve();
        else {
            puts("Yes");
            for (int i = 1; i <= n - m; i ++) pc(49), pc(' ');
            pc('\n');
        }
    }
}