#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
#define len(x) ((int)((x).size()))
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()

namespace P2{
    int n, k; 
    string s; 
    int dp[2005][2], last[2005][2], change[2005][2];
    int w(int x){
        if (x < n) return x * (x + 1) / 2;
        return x * (x + 1) / 2 - (x - n + 1) * (x - n + 2) / 2;
    }
    void solve(int _n, int _k, string _s){
        n = _n, k = _k, s = _s;
        for (int i = 0; i <= k; i++) dp[i][0] = dp[i][1] = 1e9;
        dp[0][0] = 0;
        for (int i = 0; i < k; i++){
            for (int j = 0; i + w(j) <= k; j++){
                if (dp[i][0] + j + 1 < dp[i + w(j)][j >= n]){
                    dp[i + w(j)][j >= n] = dp[i][0] + j + 1;
                    last[i + w(j)][j >= n] = j;
                    change[i + w(j)][j >= n] = (j >= n);
                }
                if (dp[i][1] + j + 1 < dp[i + w(j)][1]){
                    dp[i + w(j)][1] = dp[i][1] + j + 1;
                    last[i + w(j)][1] = j;
                    change[i + w(j)][1] = 0;
                }
            }
        }
        if (dp[k][1] == 1e9){
            cout << "Impossible" << endl;
            return ;
        }
        string res;
        int i = k, j = 1;
        while (i > 0){
            int tmp = change[i][j];
            for (int x = 0; x < last[i][j]; x++) res.push_back('0');
            res.push_back('1');
            i -= w(last[i][j]);
            j -= tmp;
        }
        res.pop_back();
        cout << res << endl;
    }
}
namespace P3{
    int n, k;
    string s;
    bitset <2001> dp[4001][51][2];
    void solve(int _n, int _k, string _s){
        n = _n, k = _k, s = _s;
        dp[0][0][0][0] = 1;
        for (int i = 1; i <= 2 * k; i++){
            for (int j = 0; j <= n; j++){
                dp[i][j][0].reset();
                dp[i][j][1].reset();
            }
            if (i <= k){
                for (int j = 0; j <= n; j++){
                    dp[i][0][0] |= dp[i - 1][j][0] << i;
                    dp[i][0][1] |= dp[i - 1][j][1] << i;
                }
            }
            for (int j = 1; j < n; j++){
                dp[i][j][0] |= dp[i - 1][j - 1][0] << i;
                dp[i][j][1] |= dp[i - 1][j - 1][1] << i;
            }
            dp[i][n][0] = (dp[i - 1][n - 1][0] | dp[i - 1][n][0]) << (n - 1);
            dp[i][n][1] = (dp[i - 1][n - 1][1] | dp[i - 1][n][1]) << (n - 1);
            dp[i][n][1] |= dp[i][n][0];
            for (int j = 0; j <= n; j++){
                if (dp[i][j][1][k] == 1){
                    int pi = i, pj = j, pd = 1, pk = k;
                    while (pi > 0){
                        if (pj == 0){
                            for (int j = 0; j <= n; j++){
                                if (dp[pi - 1][j][pd][pk - pi] == 1){
                                    cout << '0';
                                    pk -= pi;
                                    pi -= 1;
                                    pj = j;
                                    break;
                                }
                            }
                        } else if (pj == n){
                            pd = 0;
                            if (dp[pi - 1][n - 1][pd][pk - (n - 1)] == 1){
                                cout << '1';
                                pk -= n - 1;
                                pi -= 1;
                                pj = n - 1;
                            } else {
                                cout << '1';
                                pk -= n - 1;
                                pi -= 1;
                                pj = n;
                            }
                        } else {
                            cout << '1';
                            pk -= pi;
                            pi -= 1;
                            pj -= 1;
                        }
                    }
                    cout << endl;
                    return ;
                }
            }
        }
        cout << "Impossible" << endl;
    }
}
// namespace P34{
//     int n, k;
//     string s;
//     int id[52][52];
//     int used = 0;
//     const int M = 700;
//     vector <int> e[M], f[M];
//     int w[M], d[M];
//     bitset <2001> dp[2001][M][2];
//     void solve(int _n, int _k, string _s){
//         n = _n, k = _k, s = _s;
//         int a = lower_bound(all(s), '1') - s.begin(), b = n - a;
//         for (int i = 0; i < used; i++) e[i].clear(), f[i].clear(), d[i] = 0, w[i] = 0;
//         used = 0;
//         for (int i = 0; i <= a; i++){
//             for (int j = 0; j <= b; j++){
//                 id[i][j] = used;
//                 if (i < a){
//                     w[used] = i;
//                 } else {
//                     if (j < b) w[used] = -1;
//                     else w[used] = n - 1;
//                 }
//                 used++;
//             }
//         }
//         for (int j = 0; j <= b; j++) id[a + 1][j] = used;
//         w[used] = -1;
//         used++;
//         d[id[a][b]] = 1;
//         for (int i = 0; i <= a + 1; i++){
//             for (int j = 0; j <= b; j++){
//                 // cerr << w[id[i][j]] << ' ';
//                 e[id[i][j]].push_back(id[min(a + 1, i + 1)][min(b, j)]);
//                 e[id[i][j]].push_back(id[min(a + 1, i)][min(b, j + 1)]);
//                 f[id[min(a + 1, i + 1)][min(b, j)]].push_back(id[i][j]);
//                 f[id[min(a + 1, i)][min(b, j + 1)]].push_back(id[i][j]);
//             }
//             // cerr << endl;
//         }
//         dp[0][id[0][0]][0][0] = 1;
//         for (int i = 0; i <= k; i++){
//             for (int v = 0; v < used; v++){
//                 dp[i + 1][v][0].reset();
//                 dp[i + 1][v][1].reset();
//             }
//             for (int u = 0; u < used; u++){
//                 for (auto v: e[u]){
//                     dp[i + 1][v][0] |= dp[i][u][0] << (w[v] == -1? i + 1: w[v]);
//                     if (d[v]) dp[i + 1][v][d[v]] |= dp[i][u][0] << (w[v] == -1? i + 1: w[v]);
//                     dp[i + 1][v][1] |= dp[i][u][1] << (w[v] == -1? i + 1: w[v]);
//                 }
//             }
//             for (int u = 0; u < used; u++){
//                 if (dp[i + 1][u][1][k] == 1){
//                     cout << i + 1 << endl;
//                     return ;
//                 }
//             }
//         }
//         cout << "Impossible" << endl;
//     }
// }
namespace P1{
    int n, k;
    string s;
    void solve(int _n, int _k, string _s){
        n = _n, k = _k, s = _s;
        for (int i = n; i <= 15; i++){
            for (int msk = 0; msk < (1 << i); msk++){
                bool found = 0;
                int res = 0;
                for (int j = 0; j < i; j++){
                    bool diff = 0;
                    for (int k = 0; k < n; k++){
                        if (j + k < i and s[k] - '0' == ((msk >> (j + k)) & 1)){

                        } else {
                            diff = 1;
                            if (j + k >= i or s[k] - '0' == 0){
                                res += k;
                            } else {
                                res += (i - j);
                            }
                            break;
                        }
                    }
                    if (!diff) res += n - 1, found = 1;
                }
                if (found and res == k){
                    for (int j = 0; j < i; j++) cout << ((msk >> j) & 1);
                    cout << endl;
                    return ;
                }
            }
        }
        cout << "Impossible" << endl;
    }
}
void solve(){
    int n, k;
    cin >> n >> k;
    string s, t;
    cin >> s;
    if (s == "0"){
        cout << "Impossible" << endl;
        return ;
    }
    t = s;
    sort(all(t));
    if (t.back() == '0') P2::solve(n, k, s);
    else if (t.front() == '1') P3::solve(n, k, s);
    else if (n <= 15) P1::solve(n, k, s);
    else cout << "Impossible" << endl;
}

int main(){
    assert(freopen("string.in", "r", stdin));
    assert(freopen("string.out", "w", stdout));

    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    int c, t; cin >> c >> t;
    while (t--) solve();

    return 0;
}
// chennie bless me