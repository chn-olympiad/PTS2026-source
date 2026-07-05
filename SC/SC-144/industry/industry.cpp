#include <cstdio>
#include <vector>
#include <algorithm>
const int N = 100005;
struct Node {
    int id;
    std::vector < int > s;
    bool operator < (const Node &rhs) const {
        int l1 = s.size(), l2 = rhs.s.size();
        for(int i = 1; i < std::min(l1, l2) - 1; i++) {
            if(s[i] < rhs.s[i]) return 0;
            if(s[i] > rhs.s[i]) return 1;
        }
        if(l1 == l2) return id < rhs.id;
        return l1 < l2;
    }
    bool operator == (const Node &rhs) const {
        int l1 = s.size(), l2 = rhs.s.size();
        for(int i = 0; i < std::min(l1, l2); i++) {
            if(s[i] != rhs.s[i]) return 0;
        }
        return l1 == l2;
    }
};
Node a[N];
std::vector < int > e[N], sson[N];
int fa[N], h[N];
void dfs1(int u, int p) {
    for(int v : e[u]) {
        if(v == p) continue;
        fa[v] = u;
        h[v] = h[u] + 1;
        dfs1(v, u);
    }
}
std::vector < Node > tmp;
bool cmp(int x, int y) { return x > y; }
bool cmp1(const Node &x, const Node &y) { return y < x; }
void dfs(int u, int p) {
    a[u].s.clear();
    a[u].s.shrink_to_fit();
    sson[u].clear();
    sson[u].shrink_to_fit();
    a[u].id = u;
    bool son = 0;
    for(int v : e[u]) {
        if(v == p) continue;
        son = 1;
        dfs(v, u);
        for(int i : sson[v]) sson[u].push_back(i);
        sson[u].push_back(v);
    }
    if(!son) {
        a[u].s.push_back(0);
        a[u].s.push_back(1);
    } else {
        tmp.clear();
        tmp.shrink_to_fit();
        for(int v : sson[u]) {
            if(v == p) continue;
            tmp.push_back(a[v]);
        }
        std::sort(tmp.begin(), tmp.end(), cmp1);
        a[u].s.push_back(0);
        for(int i = 0; i < (int)tmp.size(); i++) {
            // printf("%d\n", i);
            for(int j : tmp[i].s) a[u].s.push_back(j);
        }
        a[u].s.push_back(1);
    }
    // printf("%d : ", u);
    // for(int i : a[u].s) printf("%d ", i);
    // puts("");
}
int n, m;
int d[N];
std::vector < int > X, Y;
int flay[N];
int main() {
    // xyy
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    int sid;
    scanf("%d", &sid);
    scanf("%d", &n);
    for(int i = 1; i < n; i++) {
        int u, v;
        scanf("%d%d", &u, &v);
        e[u].push_back(v);
        e[v].push_back(u);
        d[u]++;
        d[v]++;
    }
    int root = 0;
    for(int i = 1; i <= n; i++) {
        if(d[i] == n - 1) root = i;
    }
    dfs1(1, 0);
    scanf("%d", &m);
    while(m--) {
        int s, t, ox, oy, r;
        scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
        if(sid == 1) {
            X.clear(); Y.clear();
            if(ox) {
                int u = s, v = t;
                X.push_back(u);
                if(u != v) X.push_back(v);
                while(u != v) {
                    if(h[u] < h[v]) std::swap(u, v);
                    u = fa[u];
                    if(u != v) X.push_back(u);
                }
            } else {
                X.push_back(s);
            }
            if(oy) {
                int u = s, v = t;
                Y.push_back(u);
                if(u != v) Y.push_back(v);
                while(u != v) {
                    if(h[u] < h[v]) std::swap(u, v);
                    u = fa[u];
                    if(u != v) Y.push_back(u);
                }
            } else {
                Y.push_back(t);
            }
            int cntleafx = 0, cntrootx = 0;
            for(int i : X) {
                if(i != root) cntleafx++;
                if(i == root) cntrootx++;
            }
            int cntleafy = 0, cntrooty = 0;
            for(int i : Y) {
                if(i != root) cntleafy++;
                if(i == root) cntrooty++;
                flay[i] = 1;
            }
            if(r == 1) {
                int ans = 0;
                for(int x : X) {
                    ans += flay[x];
                }
                printf("%d\n", ans);
            } else if(r == 2) {
                int ans = 0;
                for(int x : X) {
                    ans += flay[x];
                    if(x == root) ans += cntleafy;
                    else ans += cntrooty;
                }
                printf("%d\n", ans);
            } else {
                printf("%d\n", (int)X.size() * (int)Y.size());
            }
        } else if(r == 2) {
            if(ox) {
                if(oy) {

                } else {
                    puts("1");
                }
            } else {
                if(oy) {
                    puts("1");
                } else {
                    puts("0");
                }
            }
        }else {
            X.clear(); Y.clear();
            if(ox) {
                int u = s, v = t;
                X.push_back(u);
                if(u != v) X.push_back(v);
                while(u != v) {
                    if(h[u] < h[v]) std::swap(u, v);
                    u = fa[u];
                    if(u != v) X.push_back(u);
                }
            } else {
                X.push_back(s);
            }
            if(oy) {
                int u = s, v = t;
                Y.push_back(u);
                if(u != v) Y.push_back(v);
                while(u != v) {
                    if(h[u] < h[v]) std::swap(u, v);
                    u = fa[u];
                    if(u != v) Y.push_back(u);
                }
            } else {
                Y.push_back(t);
            }
            int cntleafx = 0, cntrootx = 0;
            for(int i : X) {
                if(i != root) cntleafx++;
                if(i == root) cntrootx++;
            }
            int cntleafy = 0, cntrooty = 0;
            for(int i : Y) {
                if(i != root) cntleafy++;
                if(i == root) cntrooty++;
                flay[i] = 1;
            }
            int ans = 0;
            for(int x : X) {
                // printf("root = %d\n", x);
                dfs(x, 0);
                std::sort(a + 1, a + n + 1, cmp1);
                int same = 0;
                for(int i = 1; i <= n; i++) {
                    if(i > 1 && a[i] == a[i - 1]) same++;
                    else same = 0;
                    // printf("%d : %d\n", a[i].id, i - same);
                    if(i - same <= r) ans += flay[a[i].id];
                    else break;
                }
            }
            printf("%d\n", ans);
        }
        for(int i : Y) flay[i] = 0;
        
    }
    fclose(stdin);
    fclose(stdout);
    return 0;
}
/*
// freopen("industry.in", "r", stdin);
//freopen("industry.in", "r", stdin);
freopen("industry.in", "w", stdout);
fropen("industry.in", "r", stdin);
*/