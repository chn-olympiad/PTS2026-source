#include <bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 5005;

struct Edge {
    int u, v;
} edge[MAXN];

int p[MAXN];

signed main() {
    srand(time(nullptr));

    freopen("recollector8.in", "w", stdout);

    int c = 0, t = 5;
    cout << c << ' ' << t << '\n';

    while (t--) {
        int n = 5000;
        cout << n << '\n';

        for (int i = 2; i <= n; ++i) {
            edge[i - 1].u = rand() % (i - 1) + 1;
            edge[i - 1].v = i;

            if (rand() & 1) swap(edge[i - 1].u, edge[i - 1].v);
        }

        random_shuffle(edge + 1, edge + n);
        vector<int> can;
        for (int i = 1; i <= n; ++i) {
            can.push_back(i);
        }

        for (int i = 1; i <= n; ++i) {
            int pos = rand() % can.size();
            p[i] = can[pos];
            can.erase(can.begin() + pos, can.begin() + pos + 1);
        }

        for (int i = 1; i < n; ++i) {
            cout << p[edge[i].u] << ' ' << p[edge[i].v] << '\n';
        }
    }
}