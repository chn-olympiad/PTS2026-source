#include <bits/stdc++.h>
typedef unsigned int uint;
constexpr uint mod = 998244353;
constexpr int N = 5003;
int c, T;
int n;
std::vector<int> nxt[N];
struct mint {
    uint x;
    mint(uint x = 0) : x(x) {}
    mint& operator += (mint y) {if((x += y.x) >= mod) x -= mod; return *this;}
    mint& operator -= (mint y) {if((x -= y.x) >= mod) x += mod; return *this;}
    mint& operator *= (mint y) {x = 1ull * x * y.x % mod; return *this;}
};
mint operator + (mint x, mint y) {return x += y;}
mint operator - (mint x, mint y) {return x -= y;}
mint operator - (mint x) {return 0 - x;}
mint operator * (mint x, mint y) {return x *= y;}
std::istream& operator >> (std::istream &is, mint &x) {return is >> x.x;}
std::ostream& operator << (std::ostream &os, mint x) {return os << x.x;}
inline mint qpow(mint a, uint p) {
    mint res = 1;
    while(p) {
        if(p & 1) res *= a;
        a *= a, p >>= 1;
    }
    return res;
}
inline mint inv(mint x) {return qpow(x, mod - 2);}
mint iv[N * 2];
struct poly : std::vector<mint> {using vector<mint>::vector;};
poly& operator += (poly &x, const poly &y) {
    if(x.size() < y.size()) x.resize(y.size());
    for(int i = 0; i < y.size(); i++) x[i] += y[i];
    return x;
}
poly operator + (poly x, const poly &y) {return x += y;}
poly operator * (const poly &x, const poly &y) {
    poly z(x.size() + y.size() - 1);
    for(int i = 0; i < x.size(); i++) {
        for(int j = 0; j < y.size(); j++) {
            z[i + j] += x[i] * y[j];
        }
    }
    return z;
}
poly& operator *= (poly &x, const poly &y) {
    return x = x * y;
}
poly mulz(const poly &x, const poly &y) {
    poly z(y.size() - x.size() + 1);
    for(int i = 0; i < x.size(); i++) {
        for(int j = 0; j < z.size(); j++) {
            z[j] += x[i] * y[i + j];
        }
    }
    return z;
}
poly mulzinv(const poly &x, const poly &z) {
    poly y(z.size() + x.size() - 1);
    int t = 0;
    while(t < x.size() && x[t].x == 0u) ++t;
    mint _w = t == x.size() ? mint(0) : inv(x[t]);
    for(int i = y.size() - 1; i >= t; i--) {
        y[i] = i - t >= z.size() ? 0 : z[i - t];
        for(int j = t + 1; j < std::min(x.size(), y.size() - i + t); j++) {
            y[i] -= x[j] * y[i + j - t];
        }
        y[i] *= _w;
    }
#ifdef EBUG
std::cerr << "mulzinv\n";
    std::cerr << t << "," << "<" << _w << "\n";
    for(auto i : x) std::cerr << i << " ";
    std::cerr << "\n";
    for(auto i : z) std::cerr << i << " ";
    std::cerr << "\n";
    for(auto i : y) std::cerr << i << " ";
    std::cerr << "\n";
#endif
    return y;
}
poly p[N];
int siz[N], son[N];
void init(int u, int _f) {
    siz[u] = 1;
    if(_f) nxt[u].erase(std::find(nxt[u].begin(), nxt[u].end(), _f));
    son[u] = 0;
    for(int v : nxt[u]) {
        init(v, u);
        siz[u] += siz[v];
        if(siz[v] > siz[son[u]]) son[u] = v;
    }
    if(son[u]) {
        nxt[u].erase(std::find(nxt[u].begin(), nxt[u].end(), son[u]));
    }
}
poly getw(int len) {
    poly res(len + 1);
    for(int i = 1; i <= len; i++) res[i] = iv[i];
    return res;
}
mint solve(int u) {
    mint ans = 0;
    if(!son[u]) {
        p[u] = {0, 1};
#ifdef EBUG
        std::cerr << u << ":";
        for(int i = 0; i < p[u].size(); i++) {
            std::cerr << p[u][i] << " ";
        }
        std::cerr << "\n";
#endif
        return 0;
    }
    ans = solve(son[u]);
    for(int v : nxt[u]) {
        ans += solve(v);
    }
    poly qwq = {1};
    int _sum = 0;
    p[u].clear();
    p[u].resize(p[son[u]].size());
    for(int v : nxt[u]) {
        qwq *= p[v];
        _sum += p[v].size() - 1;
        if(p[u].size() < p[v].size()) p[u].resize(p[v].size());
    }
    _sum += p[son[u]].size() - 1;
    poly awa = mulz(qwq, getw(_sum));
    // qwq *= p[son[u]];
    // qwq = mulz(qwq, getw(_sum));
#ifdef EBUG
    assert(awa.size() == p[son[u]].size());
#endif
    for(int i = 1; i < p[son[u]].size(); i++) {
        mint w = p[son[u]][i] * i * awa[i];
#ifdef EBUG
        std::cerr << "(" << w << ")";
#endif
        p[u][i] += w;
        ans += w * siz[son[u]];
    }
    for(int &v : nxt[u]) {
//         poly awa = mulzinv(p[v], qwq);
// #ifdef EBUG
//         assert(awa.size() == p[v].size());
// #endif
//         for(int i = 1; i < p[v].size(); i++) {
//             mint w = p[v][i] * i * awa[i];
// #ifdef EBUG
//         std::cerr << i << "->" << awa[i];
//         std::cerr << "(" << w << ")";
// #endif
//             p[u][i] += w;
//             ans += w * siz[v];
//         }
        std::swap(son[u], v);
        

    poly qwq = {1};
    int _sum = 0;
    // p[u].clear();
    // p[u].resize(p[son[u]].size());
    for(int v : nxt[u]) {
        qwq *= p[v];
        _sum += p[v].size() - 1;
        // if(p[u].size() < p[v].size()) p[u].resize(p[v].size());
    }
    _sum += p[son[u]].size() - 1;
    poly awa = mulz(qwq, getw(_sum));
    // qwq *= p[son[u]];
    // qwq = mulz(qwq, getw(_sum));
#ifdef EBUG
    assert(awa.size() == p[son[u]].size());
#endif
    for(int i = 1; i < p[son[u]].size(); i++) {
        mint w = p[son[u]][i] * i * awa[i];
#ifdef EBUG
        std::cerr << "(" << w << ")";
#endif
        p[u][i] += w;
        ans += w * siz[son[u]];
    }

        std::swap(son[u], v);
    }
    p[u].insert(p[u].begin(), 0);
#ifdef EBUG
    std::cerr << u << ":";
    for(int i = 0; i < p[u].size(); i++) {
        std::cerr << p[u][i] << " ";
    }
    std::cerr << "\n";
#endif
    return ans;
}
int main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    for(int i = 1; i < N * 2; i++) iv[i] = inv(i);
    std::cin >> c >> T;
    while(T--) {
        std::cin >> n;
        for(int i = 1; i <= n; i++) nxt[i].clear();
        for(int i = 1, u, v; i < n; i++) {
            std::cin >> u >> v;
            nxt[u].push_back(v);
            nxt[v].push_back(u);
        }
        init(1, 0);
        mint res = solve(1);
        mint ans = 0;
        for(int i = 2; i <= n; i++) ans += siz[i];
        std::cout << ans - res << "\n";
    }
    return 0;
}
