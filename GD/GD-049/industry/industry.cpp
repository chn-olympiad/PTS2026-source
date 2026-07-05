#include <bits/stdc++.h>
typedef long long ll;
typedef unsigned long long ull;
constexpr int N = 100'003;
int cid, n, m;
// struct node {
//     int v, rk;
// };
// std::vector<node> nxt[N];
std::vector<int> nxt[N];
struct query {
    int s, t, ox, oy, r;
    ll ans;
} qry[N];
int d[N];
// void init() {
//     std::vector<int> _q;
//     int cur = n, cnt = 0;
//     for(int i = 1; i <= n; i++) {
//         if(!d[i]) {
//             _q.push_back(i);
//             nxt[i][0].rk = cur, ++cnt;
//         }
//     }
//     auto _upd = [&]() {
//         cur -= cnt, cnt = 0;
//         for(int u : _q) {
            
//         }
//     };
//     while(_upd, !_q.empty()) {

//     }
// }
int rk[N];
// int vis[N];
std::vector<ll> nxt2[N];
std::mt19937_64 rng(std::random_device{}());
ull hsh[N];
void brute() {
    for(int rt = 1; rt <= n; rt++) {
        // std::fill(vis + 1, vis + n + 1, 0);
        for(int i = 1; i <= n; i++) {
            d[i] = nxt[i].size(), rk[i] = n + 1;
        }
        std::vector<int> _q;
        for(int i = 1; i <= n; i++) {
            if(i != rt && d[i] == 1) {
                _q.push_back(i);
            }
        }
        int cur = n;
        while(!_q.empty()) {
            for(int u : _q) {
                std::sort(nxt[u].begin(), nxt[u].end(), [](int u, int v) {return rk[u] < rk[v];});
                // assert(d[nxt[u].back()] >= 2 || nxt[u].back() == rt);
                nxt2[u].resize(nxt[u].size() - 1);
                for(int i = 0; i < nxt2[u].size(); i++) {
                    nxt2[u][i] = hsh[rk[nxt[u][i]]];
                    if(i) nxt2[u][i] ^= nxt2[u][i - 1];
                }
            }
            auto cmp = [&](int u, int v) {
                auto& n2u = nxt2[u], n2v = nxt2[v];
                auto& nu = nxt[u], nv = nxt[v];
                int len = std::min(n2u.size(), n2v.size());
                int l = 0, r = len - 1;
                while(l <= r) {
                    int mid = (l + r) >> 1;
                    if(n2u[mid] == n2v[mid]) l = mid + 1;
                    else r = mid - 1;
                }
                if(l == len) return n2u.size() > n2v.size();
                return rk[nu[l]] < rk[nv[l]];
            };
            auto eq = [&](int u, int v) {
                auto& n2u = nxt2[u], n2v = nxt2[v];
                if(n2u.size() != n2v.size()) return false;
                return n2u.empty() || n2u.back() == n2v.back();
            };
            std::stable_sort(_q.begin(), _q.end(), cmp);
            cur -= _q.size();
            for(int i = 0, qwq = cur + 1; i < _q.size(); i++, qwq++) {
                if(i == 0 || !eq(_q[i - 1], _q[i])) rk[_q[i]] = qwq;
                else rk[_q[i]] = rk[_q[i - 1]];
            }
            std::vector<int> _nq;
            for(int u : _q) {
                for(int v : nxt[u]) {
                    if(v != rt && --d[v] == 1) {
                        _nq.push_back(v);
                    }
                }
            }
            _q = _nq;
        }
        rk[rt] = 1;
        for(int i = 1; i <= m; i++) {
            if(qry[i].s == rt) qry[i].ans = rk[qry[i].t] <= qry[i].r;
        }
#ifdef EBUG
        for(int i = 1; i <= n; i++) {
            std::cerr << rk[i] << " \n"[i == n];
        }
#endif
    }
}
int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cin >> cid;
    std::cin >> n;
    for(int i = 1, u, v; i < n; i++) {
        std::cin >> u >> v;
        // nxt[u].push_back({v, 0});
        // nxt[v].push_back({u, 0});
        nxt[u].push_back(v);
        nxt[v].push_back(u);
        ++d[u], ++d[v];
    }
    // for(int i = 1; i <= n; i++) {
    //     nxt[i].push_back({0, 0});
    // }
    std::cin >> m;
    for(int i = 1; i <= m; i++) {
        std::cin >> qry[i].s >> qry[i].t >> qry[i].ox >> qry[i].oy >> qry[i].r;
    }
    for(int i = 1; i <= n; i++) {
        hsh[i] = rng();
    }
    // init();
    brute();
    for(int i = 1; i <= m; i++) {
        std::cout << qry[i].ans << "\n";
    }
    return 0;
}
