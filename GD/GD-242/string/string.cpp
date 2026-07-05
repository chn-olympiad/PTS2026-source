#include <bits/stdc++.h>
using namespace std;
#define int long long

bool St;

int cid, t, n, k; string s;

namespace sol1{
    void sol(){
        for (int i(n); i<=15; ++i){
            for (int j(0); j<(1<<i); ++j){
                string t; for (int k(0); k<i; ++k) t.push_back('0'+(j>>k&1));
                bool fl(0); int ct(0);
                for (int l(0); l<i; ++l) for (int r(l); r<i; ++r){
                    string g(t.substr(l, r-l+1)); if (g == s) fl = 1; if (g < s) ++ct;
                }
                if (fl && ct == k){cout << t << '\n'; return;}
            }
        }
        cout << "Impossible\n";
    }
}
namespace sol2{
#define MAXN 3005
#define INF 0x3f3f3f3f
    int w[MAXN], pr[MAXN], f[MAXN]; vector<int> vec; string ans;
    void print(int x){
        if (pr[x]){print(x-w[pr[x]]); ans.push_back('1'); for (int j(1); j<=pr[x]; ++j) ans.push_back('0');}
        else for (int i(0); i<f[x]; ++i) ans.push_back('0');
        // cerr << "g:" << x << ' ' << ans.size() << ' ' << pr[x] << ' ' << x-w[pr[x]] << '\n';
    }
    void sol(){
        if (n == 1){cout << "Impossible\n"; return;}
        for (int i(1); i<=k; ++i){w[i] = 0; for (int j(1); j<=min(i, n-1); ++j) w[i] += (i-j+1);}
        // for (int i(k); i; --i) if (w[i] <= k){
        //     memset(f, 0x3f, sizeof(f)); f[w[i]] = i;
        //     for (int j(w[i]); j<=k; ++j) if (f[j] <= 1e9){
        //         for (int x(1); x<=k && j+w[x]<=k; ++x) if (f[j+w[x]] > f[j]+x) f[j+w[x]] = f[j]+x, pr[j+w[x]] = x;
        //     }
        // }
        memset(f, 0x3f, sizeof(f)); memset(pr, 0, sizeof(pr)); for (int i(n); i<=k; ++i) if (w[i] <= k) f[w[i]] = i;
        for (int j(1); j<=k; ++j) for (int x(1); x<=k && j+w[x]<=k; ++x) if (f[j+w[x]] > f[j]+x+1) f[j+w[x]] = f[j]+x+1, pr[j+w[x]] = x;
        if (f[k] > 1e9){cout << "Impossible\n"; return;} ans = ""; print(k); cout << ans << '\n';
        // cerr << f[k] << ' ' << ans.size() << '\n';
    }
}
// namespace sol3{
// typedef tuple<int, int, bool, bool> tp;
//     int w[MAXN]; map<tp, int> mp; map<tp, int> pr;
//     int dfs(int x, int nw, bool p, bool yj){
//         // cerr << x << ' ' << nw << ' ' << p << ' ' << yj << '\n';
//         if (!x && yj) return 0; int mnn(INF); if (mp.count({x, nw, p, yj})) return mp[{x, nw, p, yj}];
//         if (p || x == k){
//             for (int j(1); j<=k; ++j){
//                 int val(w[j]+nw*j); if (val > x) break; int res(dfs(x-val, nw+j, 0, yj || j >= n)+j);
//                 if (mnn > res) mnn = res, pr[{x, nw, p, yj}] = j;
//             }
//         }
//         if (x >= nw+1){
//             int res(dfs(x-(nw+1), nw+1, 1, yj)+1); if (mnn > res) mnn = res, pr[{x, nw, p, yj}] = 0;
//         }
//         return mp[{x, nw, p, yj}] = mnn;
//     }
//     void dfs(tp k){
//         auto [x, nw, p, yj] = k;
//         // cerr << "g:" << x << ' ' << nw << ' ' << p << ' ' << yj << '\n';
//         if (!x) return; int v(pr[k]);
//         if (v){
//             int val(w[v]+nw*v); dfs({x-val, nw+v, 0, yj || v >= n});
//             for (int i(1); i<=v; ++i) cout << '1';
//         }else dfs({x-(nw+1), nw+1, 1, yj}), cout << '0';
//     }
//     void sol(){
//         for (int i(1); i<=k; ++i){
//             w[i] = 0; for (int j(1); j<=min(i, n-1); ++j) w[i] += (i-j+1);
//         }
//         int res(dfs(k, 0, 0, 0)); if (res > 1e9){cout << "Impossible\n"; return;} dfs({k, 0, 0, 0}); cout << '\n';
//     }
// }

bool Ed;

signed main(){
    freopen("string.in", "r", stdin); freopen("string.out", "w", stdout);
    // cerr << (&St-&Ed)/1024.0/1024.0 << '\n';
    ios::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    for (cin >> cid >> t; t; --t){
        cin >> n >> k >> s;
        if (count(s.begin(), s.end(), '0') == n) sol2::sol();
        else sol1::sol();
        // sol1::sol();
    }

    return 0;
}

/*
0 1
2 5
00

00000

0 1
3 6
000

0 1
3 4
000

0 1
6 2000
000000

0 1
2 5
11
111

0 1
1 1997
1

0 1
1 2000
1
*/