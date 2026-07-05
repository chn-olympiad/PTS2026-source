#include <bits/stdc++.h>
using namespace std;
const int K = 2e3 + 5, N = 2e3 + 5, inf = 0x3f3f3f3f;
int c, T, n, k;
string s;
void solve1() {
    // cout << "n,k=" << n << ',' << k << '\n';
    for (int m = n; m <= 15; m++) {
        for (int c = 0; c < (1 << m); c++) {
            string t;
            for (int i = m - 1; i >= 0; i--)
                t += char((c >> i & 1) + '0');
            int cnt = 0, fl = 0;
            for (int l = 0; l < m; l++)
                for (int sz = 1; l + sz - 1 < m; sz++) {
                    string sub = t.substr(l, sz);
                    if (sub == s) fl++;
                    else if (sub < s) cnt++;
                }
            if (cnt == k && fl) return void(cout << t << '\n');
        }
    }
    cout << "Impossible\n";
}
struct piii { int i, j, k; };
bool operator==(const piii & a, const piii & b) { return a.i == b.i && a.j ==b.j && a.k == b.k; }
bool operator!=(const piii & a, const piii & b) { return !(a.i == b.i && a.j ==b.j && a.k == b.k); }
piii f[K][K][2]; // 当前已分配前i个位置，k还需要减去j，是否有出现s的状态 从哪里转移的
ostream &operator<<(ostream &os, const piii & p) {
    os << '{';
    if (p.i == inf) os << "inf"; else os << p.i; os << ',';
    if (p.j == inf) os << "inf"; else os << p.j; os << ',';
    if (p.k == inf) os << "inf"; else os << p.k; 
    return os << '}';
}
void solve2() {
    // cerr << "solve2\n";
    memset(f, 0x3f, sizeof(f));
    f[0][k][0] = {-1, -1};
    int i, j;
    for (j, i = 1; i < N; i++) {
        for (j = 0; j < i; j++) {
            int l = i - j - 1, pt;
            if (l < n) pt = l * (l + 1) / 2;
            else pt = (l - n + 2 + l) * (n - 1) / 2;
            // cout << j << " -> " << i << '\n';
            // cout << "pt=" << pt << '\n';
            // if (pt > k) break;
            bool ap = l >= n;
            for (int kk = pt; kk <= k; kk++) {
                if (f[j][kk][1] != piii{inf, inf, inf})
                    f[i][kk - pt][1] = {j, kk, 1};
                if (f[j][kk][0] != piii{inf, inf, inf})
                    f[i][kk - pt][ap] = {j, kk, 0};
            }
        }
    }
    int ii = i;
    // for (i = 0; i < ii; i++, cout << '\n')
    //     for (int kk = 0; kk <= k; kk++)
    //         cout << f[i][kk][0] << ' ';cout << '\n';
    // for (i = 0; i < ii; i++, cout << '\n')
    //     for (int kk = 0; kk <= k; kk++)
    //         cout << f[i][kk][1] << ' ';cout << '\n';
    for (i = 1; i < ii; i++) if (f[i][0][1] != piii{inf, inf, inf}) {
        vector<int> pos; piii pr = {i, 0, 1};
        while (pr != piii{inf, inf, inf}) {
            // cout << "pr=" << pr << endl;
            if (pr.i == 0) break;
            pos.push_back(pr.i), pr = f[pr.i][pr.j][pr.k];
        }
        string ans;
        // cout << "Pos:";
        // for (int x : pos) cout << x << ' '; cout << '\n';
        for (int _ = i; _; _--) ans += '0';
        for (int p : pos) ans[p - 1] = '1';
        ans.pop_back();
        cout << ans << '\n';
        return ;
    }
    cout << "Impossible\n";
}
void solve3() {
    // cerr << "solve2\n";
    memset(f, 0x3f, sizeof(f));
    f[0][k][0] = {-1, -1};
    int i, j;
    for (j, i = 1; i < N; i++) {
        for (j = 0; j < i; j++) {
            int l = i - j - 1, pt;
            if (l <= n) pt = 0;
            else pt = (l - n + 1) * (l - n) / 2;
            // cout << j << " -> " << i << '\n';
            // cout << "pt=" << pt << '\n';
            // if (pt > k) break;
            bool ap = l >= n;
            for (int kk = pt; kk <= k; kk++) {
                if (f[j][kk][1] != piii{inf, inf, inf})
                    f[i][kk - pt][1] = {j, kk, 1};
                if (f[j][kk][0] != piii{inf, inf, inf})
                    f[i][kk - pt][ap] = {j, kk, 0};
            }
        }
    }
    int ii = i;
    // for (i = 0; i < ii; i++, cout << '\n')
    //     for (int kk = 0; kk <= k; kk++)
    //         cout << f[i][kk][0] << ' ';cout << '\n';
    // for (i = 0; i < ii; i++, cout << '\n')
    //     for (int kk = 0; kk <= k; kk++)
    //         cout << f[i][kk][1] << ' ';cout << '\n';
    for (i = 1; i < ii; i++) if (f[i][0][1] != piii{inf, inf, inf}) {
        vector<int> pos; piii pr = {i, 0, 1};
        while (pr != piii{inf, inf, inf}) {
            // cout << "pr=" << pr << endl;
            if (pr.i == 0) break;
            pos.push_back(pr.i), pr = f[pr.i][pr.j][pr.k];
        }
        string ans;
        // cout << "Pos:";
        // for (int x : pos) cout << x << ' '; cout << '\n';
        for (int _ = i; _; _--) ans += '1';
        for (int p : pos) ans[p - 1] = '0';
        ans.pop_back();
        cout << ans << '\n';
        return ;
    }
    cout << "Impossible\n";
}
int main() {
    // int st = clock();
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(0), cin.tie(0);
    for (cin >> c >> T; T; T--) {
        cin >> n >> k >> s;
        int sum = 0;
        for (int i = 0; i < s.size(); i++) sum += s[i] - '0';
        if (1 <= c && c <= 3) solve1();
        else if (sum == 0) solve2();
        else solve3();
    }
    // cerr << clock() - st << "ms\n";
    return 0;
}
/*
4 1
2 4
00

*/