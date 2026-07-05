#include <bits/stdc++.h>
// #define int long long
using namespace std;
typedef long long ll;
int cas, T, K, n;
string s;
namespace A {
    void solve() {
        cin >> n >> K >> s;
        for (int i=n;i<=15;i++) {
            for (int j=0;j<(1<<i);j++) {
                int cnt = 0, ff = 0;
                for (int l=0;l<i;l++) {
                    int fl = 1;
                    for (int r=l;r<i;r++) {
                        if (fl) {
                            if (r-l >= (int)s.size()) break;
                            if ((j >> r & 1) < s[r-l] - '0') fl = 0;
                            else if ((j >> r & 1) > s[r-l] - '0') break;
                            if (r-l == (int)s.size()-1 && fl) {
                                ff = 1; break;
                            }
                        }
                        cnt++;
                    }
                }
                if (ff && cnt == K) {
                    for (int k=0;k<i;k++) cout << (j >> k & 1);
                    goto asd;
                }
            }
        }
        cout << "Impossible";
        asd:
        cout << "\n";
    }
}
namespace B {
    int c[105], v[105], m, f[2005], g[2005], mk[2005];
    void bp() {
        for (int i=0;i<=K;i++) f[i] = INT_MAX / 2, g[i] = 0;
        for (int i=1;i<=m;i++) mk[i] = 0;
        f[0] = 0;
        for (int i=1;i<=m;i++)
            for (int j=v[i];j<=K;j++)
                if (f[j-v[i]] + c[i] < f[j]) f[j] = f[j-v[i]] + c[i], g[j] = i;
        int cur = K;
        while (cur) mk[g[cur]]++, cur -= v[g[cur]];
    }
    void solve() {
        cin >> n >> K >> s;
        K -= n*(n+1)/2-1;
        if (K < 0 || n == 1 && K) {
            cout << "Impossible\n";
            return;
        }
        c[1] = 1;
        v[1] = n-1;
        for (int i=2;;i++) {
            c[i] = i;
            v[i] = i*(i-1)/2;
            if (v[i] > K || i > n) break;
            m = i;
        }
        bp();
        for (int i=2;i<=m;i++)
            for (int j=0;j<mk[i];j++) {
                for (int k=1;k<i;k++) cout << 0;
                cout << 1;
            }
        for (int i=0;i<mk[1];i++) cout << 0;
        cout << s << "\n";
    }
}
namespace C {
    void solve() {
        //freopen()
    }
}
signed main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cin.tie(0)->sync_with_stdio(0);
    cin >> cas >> T;
    while (T--) {
        if (cas <= 3) A::solve();
        else if (cas <= 6) B::solve();
        else A::solve();
    }
    return 0;
}