/*
Children, I fell from the plane.
I don't know how to solve D1T1(recollector).
It seemed that I can never solve problems with "possibility & qi wang".
Recollector looks not very difficult. But I can't solve it.
May it is even more simple than sale (?
From feelings, I got many solutions for these problems.
But in fact, most of them are wrong. And I can't code some of them.

This is the first Shengxuan I take part in.
Actually, I only got 149pts in NOIP.
Therefore, the result of this contest can't make any effect on me.
But it reflects that my OI level is very low.
I'm already Senior Grade 1, but I can solve nothing.
Where should I stay? I ask myself.

Because Chinese can't be written on Linux, I have many grammar mistakes above. Don't mind it.

I want to be involved in the "Mi Huo Xing Wei Da shang".
luogu uid 844860, username CommandSR.
*/
#include <bits/stdc++.h>
#define int long long
#define F(i, a, b) for (int i = (a); i <= (b); ++i)
#define D(i, a, b) for (int i = (a); i >= (b); --i)
#define sz(x) ((int)x.size())
#define pii pair<int,int>
#define MLE cerr<<fabs(&Med-&Mbe)/1048576.0<<"MB\n";
#define FIO ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
bool Mbe;
using namespace std;
const int N = 255;
int ID;
int n, m, a[N], b[N];
namespace sol1 {
    int c[N];
    bool p[N], qwq;
    void dfs(int u) {
        if (qwq) return;
        if (u > n-m) {
            F(i, n+1, n+n) c[i] = a[i-n];
            int ff = n+1, ee = n+n;
            F(i, 1, n-m) {
                if (p[i] == 0) c[++ee] = c[ff] ^ c[ff+1], ff += 2;
                else c[--ff] = c[ee] ^ c[ee-1], ee -= 2;
            }
            bool flag = 1;
            F(i, ff, ee) if (c[i] != b[i-ff+1]) flag = 0;
            if (flag) {
                cout << "Yes\n";
                F(i, 1, n-m) cout << p[i]+1 << ' '; cout << '\n';
                qwq = 1;
            }
            return;
        }
        p[u] = 0;
        dfs(u + 1);
        p[u] = 1;
        dfs(u + 1);
    }
    void mian() {
        qwq = 0;
        dfs(1);
        if (!qwq) cout << "No\n";
    }
}
void sol() {
    cin >> n >> m;
    F(i, 1, n) cin >> a[i];
    F(i, 1, m) cin >> b[i];
    sol1::mian();
}
bool Med;
signed main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    FIO
    int T = 1; cin >> ID >> T;
    F(_, 1, T) sol();
    // MLE
    return 0;
}
