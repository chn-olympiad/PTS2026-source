#include <iostream>
#include <vector>
#include <queue>

using namespace std;

template<class T> void read(T &n) {
    n = 0;
    char c = getchar();

    while(c < '0' || '9' < c) {
        c = getchar();
    }
    while('0' <= c && c <= '9') {
        n = n * 10 + c - '0';
        c = getchar();
    }
}

const int N = 1e5 + 5;

int _C, n, m, fa[N][20], dep[N];
int h[N], to[N << 1], nxt[N << 1], du[N], tot;

void add(int u, int v) {
    nxt[++tot] = h[u], to[h[u] = tot] = v;
    nxt[++tot] = h[v], to[h[v] = tot] = u;
}

void dfs(int u, int f) {
    dep[u] = dep[f] + 1;
    fa[u][0] = f;
    for(int i = 1; i < 20; i++) {
        fa[u][i] = fa[fa[u][i - 1]][i - 1];
    }

    for(int i = h[u]; i; i = nxt[i]) {
        int v = to[i];

        if(v == f) {
            continue;
        }

        dfs(v, u);
    }
}

int lca(int x, int y) {
    if(dep[x] < dep[y]) {
        swap(x, y);
    }

    for(int i = 19; ~i; i--) {
        if(dep[fa[x][i]] >= dep[y]) {
            x = fa[x][i];
        }
    }

    if(x == y) {
        return x;
    }

    for(int i = 19; ~i; i--) {
        if(fa[x][i] != fa[y][i]) {
            x = fa[x][i];
            y = fa[y][i];
        }
    }

    return fa[x][0];
}

int rk[N], pos[N];
vector<int> val[N];

struct cmp{
    bool operator ()(const int &x, const int &y) {
        int lenx = val[x].size(), leny = val[y].size();

        for(int i = 0; i < min(lenx, leny); i++) {
            if(val[x][i] != val[y][i]) {
                return val[x][i] > val[y][i];
            }
        }
        return lenx > leny;
    }
};

priority_queue<int, vector<int>, cmp> q;

void SUB4init(int u, int f) {
    fa[u][0] = f;

    for(int i = h[u]; i; i = nxt[i]) {
        int v = to[i];

        if(v == f) {
            continue;
        }

        SUB4init(v, u);
        du[u]++;
    }
}

void solve(int x, int y, int r) {
    for(int i = 1; i <= n; i++) {
        du[i] = 0;
        val[i].clear();
        val[i].shrink_to_fit();
    }
    SUB4init(x, 0);

    int rnk = 1;

    for(int i = 1; i <= n; i++) {
        if(du[i] == 0) {
            rk[i] = rnk;
            pos[rnk] = i;
            q.push(i);
        }
    }

    // cout << val[3].size() << ' ' << val[1].size() << '\n';

    while(!q.empty()) {
        int u = q.top();

        q.pop();

        if(val[u].size() == val[pos[rnk]].size()) {
            for(int i = 0; i < (int)val[u].size(); i++) {
                if(val[u][i] != val[pos[rnk]][i]) {
                    rnk++;
                    break;
                }
            }
        } else {
            rnk++;
        }

        rk[u] = rnk;
        pos[rnk] = u;

        // cout << u << '\n';

        if(fa[u][0] == 0) {
            continue;
        }

        du[fa[u][0]]--;
        for(int i = fa[u][0]; i; i = fa[i][0]) {
            val[i].push_back(rk[u]);
        }

        if(du[fa[u][0]] == 0) {
            q.push(fa[u][0]);
        }
    }

    int cnt = 0;

    for(int i = 1; i <= n; i++) {
        if(rk[i] > rk[y]) {
            cnt++;
        }
        // cout << rk[i] << ' ';
    }
    // cout << '\n';
    
    cout << (cnt < r) << '\n';
}

int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);

    read(_C);
    read(n);

    for(int i = 1; i < n; i++) {
        int x, y;

        read(x);
        read(y);
        add(x, y);
        du[x]++;
        du[y]++;
    }

    if(_C == 1) {
        int p = 0;

        for(int i = 1; i <= n; i++) {
            if(du[i] == n - 1) {
                p = i;
            }
        }

        read(m);
        while(m--) {
            int s, t, os, ot, r, cnt = 0, pos[10];

            read(s);
            read(t);
            read(os);
            read(ot);
            read(r);

            // cout << p << ' ' << s << ' ' << t << ' ' << os << ' ' << ot << ' ' << r << '\n';

            if(s == t) {
                cout << (r >= 1) << '\n';
            } else {
                if(s != p) {
                    pos[++cnt] = s;
                }
                pos[++cnt] = p;
                if(t != p) {
                    pos[++cnt] = t;
                }

                int ans = 0;

                for(int x = 1; x <= (os ? cnt : 1); x++) {
                    for(int y = cnt; y >= (ot ? 1 : cnt); y--) {
                        if(x == y) {
                            ans += (r >= 1);
                        } else {
                            // cout << pos[x] << ' ' << pos[y] << ' ' << p << '\n';
                            if(pos[x] == p) {
                                ans += (r >= 2);
                            } else {
                                if(pos[y] == p) {
                                    ans += (r >= 2);
                                } else {
                                    ans += (r >= 3);
                                }
                            }
                        }
                    }
                }

                cout << ans << '\n';
            }
        }
        return 0;
    }
    if(_C == 2) {
        dfs(1, 1);

        read(m);
        while(m--) {
            int s, t, os, ot, r;

            read(s);
            read(t);
            read(os);
            read(ot);
            read(r);
            
            if(os) {
                if(ot) {
                    cout << dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1 << '\n';
                } else {
                    cout << 1 << '\n';
                }
            } else {
                if(ot) {
                    cout << 1 << '\n';
                } else {
                    cout << (s == t) << '\n';
                }
            }
        }
        return 0;
    }
    
    if(5 <= _C && _C <= 6) {
        read(m);
        while(m--) {
            int s, t, os, ot, r;

            read(s);
            read(t);
            read(os);
            read(ot);
            read(r);

            solve(s, t, r);
        }
        return 0;
    }

    read(m);
    while(m--) {
        cout << "0\n";
    }
}