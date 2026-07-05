

#include <ctime>
#include <random>
#include <cstdio>
#include <vector>
#include <string>
#include <algorithm>
#include <assert.h>
#define ll long long
#define ull unsigned long long

using namespace std;

mt19937 rnd(time(0));
const ull D = 3;
int C;
int N;
vector<int> E[100009];
int M;
namespace R2 {
    int fa[100009], dep[100009], siz[100009], son[100009];
    void Dfs1 (int x, int p) {
        fa[x] = p, dep[x] = dep[p] + 1, siz[x] = 1;
        for (int v : E[x])
            if (v != p) {
                Dfs1(v, x), siz[x] += siz[v];
                if (siz[v] > siz[son[x]]) son[x] = v;
            }
    }
    int top[100009];
    void Dfs2 (int x, int t) {
        top[x] = t;
        if (son[x]) Dfs2(son[x], t);
        for (int v : E[x])
            if (v != fa[x] && v != son[x]) Dfs2(v, v);
    }
    void Init () {Dfs1(1, 0), Dfs2(1, 1);}
    int LCA (int a, int b) {
        while (top[a] != top[b]) {
            if (dep[top[a]] > dep[top[b]]) a = fa[top[a]];
            else b = fa[top[b]];
        }
        return dep[a] < dep[b] ? a : b;
    }
    int Dis (int a, int b) {return dep[a] + dep[b] - 2 * dep[LCA(a, b)];}
}
struct Val {
    char c; ull s;
};
ull P3[2000009];
int L, R, mid;
struct Node {
    string v;
    // vector<Val> v;
    const bool operator < (const Node &b) const {
        // L = 0, R = min(v.size(), b.v.size()) - 1;
        // while (L < R) {
        //     mid = L + R + 1 >> 1;
        //     if (v[mid].s == b.v[mid].s) L = mid;
        //     else R = mid - 1;
        // }
        // if (L == min(v.size(), b.v.size()) - 1) return v.size() != b.v.size() ? v.size() < b.v.size() : 0;
        // return v[L + 1].c < b.v[L + 1].c;
        return v < b.v;
    }
    const bool operator > (const Node &b) const {
        // L = 0, R = min(v.size(), b.v.size()) - 1;
        // while (L < R) {
        //     mid = L + R + 1 >> 1;
        //     if (v[mid].s == b.v[mid].s) L = mid;
        //     else R = mid - 1;
        // }
        // if (L == min(v.size(), b.v.size()) - 1) return v.size() != b.v.size() ? v.size() > b.v.size() : 0;
        // return v[L + 1].c > b.v[L + 1].c;
        return v > b.v;
    }
} na[100009];
bool Cmp (int a, int b) {return na[a] < na[b];}
template<typename T>
struct FHQ {
    struct Node {
        T vl; int ky;
        int siz, c;
        int s[2];
    } tr[800009];
    int idx;
    void PushUp (int x) {tr[x].siz = tr[tr[x].s[0]].siz + tr[tr[x].s[1]].siz + tr[x].c;}
    int Merge (int a, int b) {
        if (!a || !b) return a | b;
        if (tr[a].ky < tr[b].ky) {
            tr[a].s[1] = Merge(tr[a].s[1], b);
            PushUp(a);
            return a;
        }
        tr[b].s[0] = Merge(a, tr[b].s[0]);
        PushUp(b);
        return b;
    }
    //<v, >=v
    void Split (int x, const T& v, int &p, int &q, bool d) {
        if (!x) {p = q = 0; return;}
        if (!d) {
            if (tr[x].vl < v) {
                p = x;
                Split(tr[x].s[1], v, tr[x].s[1], q, d);
            }
            else {
                q = x;
                Split(tr[x].s[0], v, p, tr[x].s[0], d);
            }
        }
        else {
            if (tr[x].vl > v) {
                q = x;
                Split(tr[x].s[0], v, p, tr[x].s[0], d);
            }
            else {
                p = x;
                Split(tr[x].s[1], v, tr[x].s[1], q, d);
            }
        }
        PushUp(x);
    }
    int rt;
    int Create (const T &v) {
        tr[++idx] = {v, (int)(rnd()), 1, 1, {0, 0}};
        return idx;
    }
    void Insert (const T &v) {
        int a, b, t;
        Split(rt, v, a, b, 0);
        Split(b, v, t, b, 1);
        if (!t) t = Create(v);
        else tr[t].c++, tr[t].siz++;
        rt = Merge(a, Merge(t, b));
    }
    void Del (const T &v) {
        int a, b, t;
        Split(rt, v, a, b, 0);
        Split(b, v, t, b, 1);
        tr[t].c--, tr[t].siz--;
        if (!tr[t].c) t = 0;
        rt = Merge(a, Merge(t, b));
    }
    int Rnk (const T &v) {
        int a, b, t;
        Split(rt, v, a, b, 0);
        t = tr[a].siz + 1;
        rt = Merge(a, b);
        return t;
    }
}; FHQ<Node> tr;
void Calc (int x) {
    na[x].v.clear();
    na[x].v += '0';
    sort(E[x].begin(), E[x].end(), Cmp);
    for (int v : E[x]) na[x].v.append(na[v].v);
    na[x].v += '1';
    tr.Insert(na[x]);
}
int fa[100009];
void Dfs (int x, int p) {
    fa[x] = p;
    for (int &v : E[x])
        if (v == p) {swap(v, E[x].back()), E[x].pop_back(); break;}
    for (int v : E[x]) Dfs(v, x);
    Calc(x);
}
struct Qry {
    int t, r, id;
}; vector<Qry> qry[100009];
ll res[100009];
void Solve (int x, int p) {
    assert(tr.idx <= 8e5);
    for (Qry q : qry[x]) res[q.id] += (tr.Rnk(na[q.t]) <= q.r);
    int v, id = 1;
    for (int i = 0; i < E[x].size(); i++) {
        v = E[x][i];
        if (v != p) {
            v = E[x][i];
            E[x].erase(E[x].begin() + i);
            tr.Del(na[x]);
            Calc(x);
            // na[x].v.erase(na[x].v.begin() + id, na[x].v.begin() + id + na[v].v.size());
            // tr.Insert(na[x]);

            E[v].push_back(x);
            tr.Del(na[v]);
            Calc(v);
            Solve(v, x);
            E[x].insert(E[x].begin() + i, v);
            tr.Del(na[x]);
            Calc(x);
            for (int &t : E[v])
                if (t == x) {swap(t, E[v].back()), E[v].pop_back(); break;}
            tr.Del(na[v]);
            Calc(v);
            id += na[v].v.size();
        }
    }
}
vector<int> X, Y;

int main () {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    scanf("%d", &C);
    scanf("%d", &N);
    P3[0] = 1;
    for (int i = 1; i <= 2 * N; i++) P3[i] = P3[i - 1] * 3;
    int a, b;
    for (int i = 1; i < N; i++) {
        scanf("%d%d", &a, &b);
        E[a].push_back(b), E[b].push_back(a);
    }
    scanf("%d", &M);
    int s, t, ox, oy, r;
    if (C == 2) {
        R2::Init();
        while (M--) {
            scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
            if (!ox && !oy) puts("0");
            else if (!ox || !oy) puts("1");
            else printf("%d\n", R2::Dis(s, t) + 1);
        }
        return 0;
    }
    int rt = 1;
    if (C == 1) {
        for (int i = 1; i <= N; i++)
            if (E[i].size() > E[rt].size()) rt = i;
    }
    Dfs(rt, 0);
    for (int i = 1; i <= M; i++) {
        scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
        if (!ox && !oy) qry[s].push_back({t, r, i});
        else {
        }
    }
    Solve(rt, 0);
    for (int i = 1; i <= M; i++) printf("%lld\n", res[i]);
    return 0;
}