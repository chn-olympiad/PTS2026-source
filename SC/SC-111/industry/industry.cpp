#include <cstdio>
#include <vector>

int read() {
    int num = 0;
    char c = getchar();
    while (c < '0' || c > '9') {
        c = getchar();
    }
    while (c >= '0' && c <= '9') {
        num = num * 10 + (c & 15), c = getchar();
    }
    return num;
}

int cid, n, head[100000], to[200000], nxt[200000], depth[100000], fa[100000][20], rt;

void addEdge(int id, int u, int v) {
    to[id] = v, nxt[id] = head[u], head[u] = id;
    return;
}

void dfsInit(int id, int f) {
    fa[id][0] = f;
    for (int i = 1; i < 20; i ++) {
        fa[id][i] = fa[fa[id][i - 1]][i - 1];
    }
    for (int i = head[id]; i; i = nxt[i]) {
        if (to[i] ^ f) {
            depth[to[i]] = depth[id] + 1, dfsInit(to[i], id);
        }
    }
    return;
}

int lca(int x, int y) {
    if (depth[x] < depth[y]) {
        x ^= y ^= x ^= y;
    }
    for (int i = 19; ~i; i --) {
        if ((depth[x] - depth[y]) >> i) {
            x = fa[x][i];
        }
    }
    if (x == y) {
        return x;
    }
    for (int i = 19; ~i; i --) {
        if (fa[x][i] ^ fa[y][i]) {
            x = fa[x][i], y = fa[y][i];
        }
    }
    return fa[x][0];
}

void init() {
    n = read();
    for (int i = 1; i < n; i ++) {
        int u = read() - 1, v = read() - 1;
        addEdge(i << 1, u, v), addEdge(i << 1 | 1, v, u);
    }
    dfsInit(0, 0);
    if (cid == 1) {
        if (!nxt[head[0]]) {
            rt = to[head[0]];
        }
    }
    return;
}

int f(int x, int y) {
    return ((x == y) ? 1 : ((x == rt || y == rt) ? 2 : 3));
}

void calculate() {
    int q = read();
    while (q --) {
        int s = read() - 1, t = read() - 1, op_x = read(), op_y = read(), K = read();
        if (s == t) {
            printf("1\n");
            continue;
        }
        if (K == 1) {
            if (op_x && op_y) {
                printf("%d\n", depth[s] + depth[t] - (depth[lca(s, t)] << 1) + 1);
            } else if (op_x || op_y) {
                printf("1\n");
            } else {
                printf("0\n");
            }
            continue;
        }
        if (K == n) {
            int len = depth[s] + depth[t] - (depth[lca(s, t)] << 1) + 1;
            int x = (op_x ? len : 1), y = (op_y ? len : 1);
            printf("%lld\n", 1ll * x * y);
            continue;
        }
        if (cid == 1) {
            std::vector<int> path = {s, t};
            if ((s ^ rt) && (t ^ rt)) {
                path.push_back(rt);
            }
            std::vector<int> X = {s}, Y = {t};
            if (op_x) {
                X = path;
            }
            if (op_y) {
                Y = path;
            }
            int ans = 0;
            for (int x: X) {
                for (int y: Y) {
                    ans += (f(x, y) <= K);
                }
            }
            printf("%d\n", ans);
            continue;
        }
    }
    return;
}

void solve() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    cid = read(), init(), calculate();
    return;
}

int main() {
    solve();
    return 0;
}