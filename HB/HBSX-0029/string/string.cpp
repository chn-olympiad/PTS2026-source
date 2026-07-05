#include <bits/stdc++.h>
using namespace std;
#define rep(i, l, r, ...) for (int i = int(l), ##__VA_ARGS__; i <= int(r); ++i)
#define per(i, r, l, ...) for (int i = int(r), ##__VA_ARGS__; i >= int(l); --i)
#define int ll
typedef long long ll;
#define endl '\n'
int c, T = 1;

namespace LCL {
    constexpr int MAXN = 2e5 + 10, MAXV = MAXN << 2, P = 998244353;
    inline int chkmn(int &x, int y) { return x = min(x, y); }
    inline int chkmx(int &x, int y) { return x = max(x, y); }
    inline int add(int &x, int y) { return (x += y) >= P ? x -= P : x; }
    inline int tadd(int x, int y) { return add(x, y); }
    inline int mul(int &x, int y) { return (x *= y) %= P; }
    int n, k;
    string s;
    namespace SUB1 {
        bool chk(string t) {
            int n = t.size(), cnt = 0;
            rep(i, 0, n - 1) rep(j, i, n - 1) if ((cnt += t.substr(i, j - i + 1) < s) > k) return 0;
            return cnt == k;
        }
        void work() {
            map<string, bool> vis;
            queue<string> q;
            q.emplace(s);
            while (!q.empty()) {
                string t = q.front();
                q.pop();
                if (t.size() >= 16)
                    break;
                if (chk(t))
                    return cout << t << endl, void();
                auto ins = [&](string nt) {
                    if (vis[nt])
                        return;
                    vis[nt] = 1, q.push(nt);
                };
                ins("0" + t), ins(t + "0"), ins("1" + t), ins(t + "1");
            }
            cout << "Impossible\n";
        }
    } // namespace SUB1

    void main() {
        cin >> n >> k >> s;
        if (n <= 15)
            return SUB1::work();
        cout << "Impossible\n";
    }
}

signed main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cin >> c >> T;
    while (T--)
        LCL::main();
    return 0;
}