#include "starmap.h"
#include <vector>

void init(int c, int t) {
    return;
}

void deal3(int n, int m, std::vector<int> u, std::vector<int> v) {
    std::vector<int> cnt(n);
    std::vector<std::vector<bool>> E(n, std::vector<bool>(n, 1));
    for (int i = 0; i < m; i ++) {
        -- u[i], -- v[i], E[u[i]][v[i]] = E[v[i]][u[i]] = 0;
    }
    for (int i = 0; i < n; i ++) {
        E[i][i] = 0;
        for (int j = 0; j < n; j ++) {
            cnt[i] += E[i][j];
        }
    }
    int ans = n * (n - 1);
    for (int i = 0; i < n; i ++) {
        ans -= cnt[i] & 1;
    }
    report(ans >> 1);
    while (1) {
        int pos = -1;
        for (int i = 0; i < n; i ++) {
            if (cnt[i] > 1) {
                pos = i;
                break;
            }
        }
        if (!~pos) {
            break;
        }
        int x = -1, y = -1;
        for (int i = 0; i < n; i ++) {
            if (E[pos][i]) {
                if (!~x) {
                    x = i;
                } else {
                    y = i;
                    break;
                }
            }
        }
        invert({pos + 1, x + 1, y + 1});
        E[pos][x] = E[x][pos] = E[pos][y] = E[y][pos] = 0, cnt[pos] -= 2, cnt[x] --, cnt[y] --;
        if (E[x][y]) {
            E[x][y] = E[y][x] = 0, cnt[x] --, cnt[y] --;
        } else {
            E[x][y] = E[y][x] = 1, cnt[x] ++, cnt[y] ++;
        }
    }
    return;
}

std::vector<int> gen(int a, int b, int c, int d, int k) {
    std::vector<int> V;
    int z = 0;
    while (V.size() < k) {
        z ++;
        if ((z ^ a) && (z ^ b) && (z ^ c) && (z ^ d)) {
            V.push_back(z);
        }
    }
    return V;
}

int find(std::vector<int> &V, int x, int y, std::vector<int> &exist) {
    bool op_x = 0, op_y = 0;
    while (1) {
        if (exist[V.back()]) {
            if (V.back() == x) {
                op_x = 1;
            } else if (V.back() == y) {
                op_y = 1;
            } else {
                break;
            }
        }
        V.pop_back();
    }
    int z = V.back();
    if (op_x) {
        V.push_back(x);
    }
    if (op_y) {
        V.push_back(y);
    }
    return z;
}

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    if (k == 3) {
        deal3(n, m, u, v);
        return;
    }
    std::vector<int> deg(n, n - 1);
    for (int i = 0; i < m; i ++) {
        deg[-- u[i]] --, deg[-- v[i]] --;
    }
    int sm = 0, ans = 0, tot = (n * (n - 1)) >> 1;
    for (int i = 0; i < n; i ++) {
        sm += deg[i], ans += deg[i] & 1;
    }
    sm >>= 1, ans >>= 1;
    if (k & 1 ^ 1) {
        if ((k * (k - 1)) >> 1 & 1) {
            report(tot);
        } else {
            report(tot - (sm & 1));
        }
    } else if ((k * (k - 1)) >> 1 & 1) {
        report(tot - ans);
    } else if ((ans ^ sm) & 1) {
        report(tot - ans - (ans ? 1 : 3));
    } else {
        report(tot - ans);
    }
    std::vector<std::vector<int>> exist(n, std::vector<int>(n, 1));
    std::vector<std::vector<int>> E(n);
    std::vector<std::pair<int, int>> edges;
    for (int i = 0; i < m; i ++) {
        exist[u[i]][v[i]] = exist[v[i]][u[i]] = 0;
    }
    for (int i = 0; i < n; i ++) {
        exist[i][i] = 0;
    }
    if ((k & 1) ? ((sm ^ ans) & 1) : (sm & 1)) {
        if ((k * (k - 1)) >> 1 & 1) {
            for (int i = 0; i < k; i ++) {
                for (int j = 0; j < k; j ++) {
                    if (i ^ j) {
                        exist[i][j] ^= 1;
                    }
                }
            }
            p --, invert(gen(0, 0, 0, 0, k));
        }
    }
    for (int i = 0; i < n; i ++) {
        deg[i] = 0;
        for (int j = 0; j < n; j ++) {
            deg[i] += exist[i][j];
        }
    }
    if (k & 1) {
        std::vector<int> pos;
        for (int i = 0; i < n; i ++) {
            if (deg[i] & 1) {
                pos.push_back(i);
            }
        }
        if (((ans ^ sm) & 1) && ((k * (k - 1)) >> 1 & 1 ^ 1)) {
            int x = 0, y = 1, z = 2;
            if (!pos.empty()) {
                x = pos.back(), pos.pop_back();
                y = pos.back(), pos.pop_back();
                z = ((x && y) ? 0 : ((x == 1 || y == 1) ? 2 : 1));
                exist[x][y] ^= 1, exist[y][x] ^= 1;
            }
            exist[x][y] ^= 1, exist[y][x] ^= 1;
            exist[x][z] ^= 1, exist[z][x] ^= 1;
            exist[y][z] ^= 1, exist[z][y] ^= 1;
        }
        for (int i = 0; i < pos.size(); i += 2) {
            int x = pos[i], y = pos[i | 1];
            exist[x][y] ^= 1, exist[y][x] ^= 1;
        }
    } else {
        std::vector<int> pos;
        if ((sm & 1) && ((k * (k - 1)) >> 1 & 1 ^ 1)) {
            deg[0] ^= 1; deg[1] ^= 1;
            exist[0][1] ^= 1, exist[1][0] ^= 1;
        }
        for (int i = 0; i < n; i ++) {
            if (deg[i] & 1) {
                pos.push_back(i);
            }
        }
        for (int i = 0; i < pos.size(); i += 2) {
            int x = pos[i], y = pos[i | 1];
            std::vector<int> V = gen(x + 1, y + 1, 0, 0, k - 1);
            V.push_back(x + 1), p --, invert(V), V.pop_back();
            V.push_back(y + 1), p --, invert(V), V.pop_back();
            for (int z: V) {
                exist[x][z - 1] ^= 1, exist[z - 1][x] ^= 1;
                exist[y][z - 1] ^= 1, exist[z - 1][y] ^= 1;
            }
        }
    }
    for (int i = 0; i < n; i ++) {
        deg[i] = 0;
        for (int j = 0; j < n; j ++) {
            if (exist[i][j]) {
                E[i].push_back(j), deg[i] ++, edges.push_back({i, j});
            }
        }
    }
    while (1) {
        bool flag = 1;
        std::vector<std::pair<int, int>> stk;
        while (!edges.empty()) {
            int u = edges.back().first, v = edges.back().second;
            edges.pop_back();
            if (!exist[u][v]) {
                continue;
            }
            stk.push_back({u, v});
            if (deg[u] == 1 || deg[v] == 1) {
                continue;
            }
            int x = -1, y = -1;
            if (deg[u] == 2 && deg[v] == 2) {
                x = find(E[u], v, -1, exist[u]), y = find(E[v], u, -1, exist[v]);
                if (x == y) {
                    continue;
                }
            } else if (deg[v] == 2) {
                y = find(E[v], u, -1, exist[v]), x = find(E[u], v, y, exist[u]);
            } else {
                x = find(E[u], v, -1, exist[u]), y = find(E[v], u, x, exist[v]);
            }
            if (p < 4) {
                return;
            }
            flag = 0, stk.pop_back();
            std::vector<int> V = gen(x + 1, u + 1, v + 1, y + 1, k - 2);
            V.push_back(x + 1), V.push_back(u + 1), p --, invert(V), V.pop_back(), V.pop_back();
            V.push_back(u + 1), V.push_back(v + 1), p --, invert(V), V.pop_back(), V.pop_back();
            V.push_back(v + 1), V.push_back(y + 1), p --, invert(V), V.pop_back(), V.pop_back();
            V.push_back(y + 1), V.push_back(x + 1), p --, invert(V), V.pop_back(), V.pop_back();
            exist[x][u] = exist[u][x] = exist[u][v] = exist[v][u] = exist[v][y] = exist[y][v] = 0;
            deg[u] -= 2, deg[v] -= 2;
            if (exist[x][y]) {
                exist[x][y] = exist[y][x] = 0, deg[x] -= 2, deg[y] -= 2;
            } else {
                exist[x][y] = exist[y][x] = 1, E[x].push_back(y), E[y].push_back(x), edges.push_back({x, y});
            }
        }
        if (flag) {
            break;
        }
        while (!stk.empty()) {
            edges.push_back(stk.back()), stk.pop_back();
        }
    }
    std::vector<bool> used(n);
    std::vector<std::pair<int, std::pair<int, int>>> blocks;
    for (int i = 0; i < n; i ++) {
        if (deg[i] && !used[i]) {
            int x = -1, y = -1;
            while (!exist[i][E[i].back()]) {
                E[i].pop_back();
            }
            x = E[i].back(), E[i].pop_back();
            while (!exist[i][E[i].back()]) {
                E[i].pop_back();
            }
            y = E[i].back(), blocks.push_back({i, {x, y}}), used[x] = used[y] = 1;
        }
    }
    for (int i = 0; i < blocks.size(); i += 2) {
        int u = blocks[i << 1].first, v = blocks[i << 1 | 1].first;
        int a = blocks[i << 1].second.first, b = blocks[i << 1].second.second;
        int c = blocks[i << 1 | 1].second.first, d = blocks[i << 1 | 1].second.second;
        if (p < 12) {
            return;
        }
        std::vector<int> V = gen(a + 1, b + 1, c + 1, d + 1, k - 2);
        V.push_back(a + 1), V.push_back(b + 1), p --, invert(V), V.pop_back(), V.pop_back();
        V.push_back(c + 1), V.push_back(d + 1), p --, invert(V), V.pop_back(), V.pop_back();
        V.push_back(a + 1), V.push_back(c + 1), p --, invert(V), V.pop_back(), V.pop_back();
        V.push_back(b + 1), V.push_back(d + 1), p --, invert(V), V.pop_back(), V.pop_back();
        V = gen(u + 1, v + 1, a + 1, c + 1, k - 2);
        V.push_back(u + 1), V.push_back(v + 1), p --, invert(V), V.pop_back(), V.pop_back();
        V.push_back(u + 1), V.push_back(a + 1), p --, invert(V), V.pop_back(), V.pop_back();
        V.push_back(a + 1), V.push_back(c + 1), p --, invert(V), V.pop_back(), V.pop_back();
        V.push_back(c + 1), V.push_back(v + 1), p --, invert(V), V.pop_back(), V.pop_back();
        V = gen(u + 1, v + 1, b + 1, d + 1, k - 2);
        V.push_back(u + 1), V.push_back(v + 1), p --, invert(V), V.pop_back(), V.pop_back();
        V.push_back(u + 1), V.push_back(b + 1), p --, invert(V), V.pop_back(), V.pop_back();
        V.push_back(b + 1), V.push_back(d + 1), p --, invert(V), V.pop_back(), V.pop_back();
        V.push_back(d + 1), V.push_back(v + 1), p --, invert(V), V.pop_back(), V.pop_back();
    }
    return;
}