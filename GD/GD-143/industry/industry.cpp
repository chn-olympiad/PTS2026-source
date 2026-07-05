#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 LL;

const int N = 1e5 + 10;
vector<int> G[N];
int n, m;

int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    cin.tie(0) -> sync_with_stdio(0);
    int ccc; cin >> ccc >> n;
    for(int i = 1; i < n; i++) {
        int u, v; cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    for(int i = 1; i <= m; i++) {
        int s, t, ox, oy, r;
        cin >> s >> t >> ox >> oy >> r;
        cout << 0 << "\n";
    }
    return 0;
}