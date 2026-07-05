#include<bits/stdc++.h>
using namespace std;
#define int long long
#define P emplace_back
#define pii pair<int, int>
#define fi first
#define se second
#define rep(i, a, b) for(int i = (a); i <= (b); i++)
#define per(i, a, b) for(int i = (a); i >= (b); i--)
#define all(a) a.begin(), a.end()
#define CLEAR(a, v) memset(a, (v), sizeof(a))
bool MBE;
namespace SOLVER {
const int N = 255;
int n, m, a[N], b[N], s[N], fl, f[N][N]; vector<int> st, ans;
void dfs(int t, vector<int> g) {
    if(fl) return;
    int flag = (t == m); rep(i, 1, t) flag &= (b[i] == g[i - 1]); 
    if(flag) {fl = 1; for(int x : st) ans.P(x); return;} 
    if(t <= 1) return; vector<int> L; L.reserve(t - 1); 
    rep(i, 2, g.size() - 1) L.P(g[i]); L.P(g[0] ^ g[1]);
    st.P(1), dfs(t - 1, L), st.pop_back(); 
    if(t == 2) return; vector<int> R; R.reserve(t - 1); 
    R.P(g[g.size() - 1] ^ g[g.size() - 2]); rep(i, 0, g.size() - 3) R.P(g[i]);
    st.P(2); dfs(t - 1, R); st.pop_back();
}
void MAIN(int id) {
    cin >> n >> m; rep(i, 1, n) cin >> a[i]; rep(i, 1, m) cin >> b[i];
    int s = 0; rep(i, 1, n) s ^= a[i]; rep(i, 1, m) s ^= b[i];
    if(s) {cout << "No\n"; return;} ans.clear();
    if(n <= 16) {
        fl = 0, st.clear(); vector<int> res; rep(i, 1, n) res.P(a[i]); dfs(n, res);
        if(!fl) cout << "No\n"; 
        else {cout << "Yes\n"; for(int x : ans) cout << x << ' '; cout << '\n';}
        return;
    }
    if(m == 1) {cout << "Yes\n"; rep(i, 1, n - m) cout << "1 "; cout << '\n'; return;}
}
}
bool MED;
signed main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    cin.tie(0), cout.tie(0), ios::sync_with_stdio(0);
    int id, T = 1; cin >> id >> T; while(T--) SOLVER::MAIN(id);
    cerr << (&MBE - &MED) / 1024 << " kb, " << clock() * 1000 / CLOCKS_PER_SEC << " ms" << endl;
} 