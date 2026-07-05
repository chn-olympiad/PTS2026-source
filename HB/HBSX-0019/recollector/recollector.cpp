// Special A - 8pts.

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

constexpr ll Mod = 998244353ll;
constexpr int N = 5005;

int c, t, n;
vector <int> G[N];

int main() {
    FILE *FIN = freopen("recollector.in", "r", stdin), FILE *FOUT = freopen("recollector.out", "w", stdout);

    cin.tie(0) -> sync_with_stdio(false);

    cin >> c >> t;

    while (t--) {
        cin >> n;

        for (int i = 1; i <= n; ++i) G[i].resize(0u);
        
        for (int i = 1, u, v; i < n; ++i) {
            cin >> u >> v;
            G[u].emplace_back(v), G[v].emplace_back(u);
        }

        cout << 0 << '\n';
    }

    return 0;
}