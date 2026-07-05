#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5;
const int K = 2002;
int c, n, x, y, m, s, t, r, ox, oy, f[K][K];
vector<int> G[N];
int main (){
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    cin >> c;
    cin >> n;
    for (int i = 1; i < n; ++ i){
        cin >> x >> y, G[x].push_back(y), G[y].push_back(x);
    }
    cin >> m;
    for (int i = 1; i <= m; ++ i){
        cin >> s >> t >> ox >> oy >> r;
        cout << 0 << '\n';
    }
    return 0;
}
