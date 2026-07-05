#include<bits/stdc++.h>
using namespace std;
inline int read() {
    int x = 0, f = 1;
    char ch = getchar();
    while(ch < '0' || ch > '9') {
        if(ch == '-')   f = -1;
        ch = getchar();
    }
    while(ch >= '0' && ch <= '9') {
        x = (x << 3) + (x << 1) + ch - '0';
        ch = getchar();
    }
    return x * f;
}
struct node {
    vector<int> vc;
}f[105];
inline int solve(node x, node y) {
    int len1 = x.vc.size(), len2 = y.vc.size();
    for(int i = 0; i < min(len1, len2); ++i) {
        int op = solve(f[x.vc[i]], f[y.vc[i]]);
        if(op != 0) return op;
    }
    if(x.vc.size() > y.vc.size())   return 1;
    if(y.vc.size() > x.vc.size())   return -1;
    return 0;
}
bool cmp(int x, int y) {
    return solve(f[x], f[y]) >= 0;
}
int Tesc, n, head[100005], tail[200005], nxt[200005], tot, deg[100005], F[105][105];
void add_edge(int u, int v) {
    tail[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
    tail[++tot] = u;
    nxt[tot] = head[v];
    head[v] = tot;
    ++deg[u]; ++deg[v];
    return;
}
namespace Sub1 {
    int Rt;
    vector<int> tmp;
    vector<int> calc(int x, int y) {
        tmp.clear();
        if(x == Rt && y == Rt) {
            tmp.push_back(Rt);
        }
        else if(x != Rt && y != Rt) {
            if(x != y) { tmp.push_back(x); tmp.push_back(y); tmp.push_back(Rt); }
            else   { tmp.push_back(x);}
        }
        else {
            tmp.push_back(Rt);
            if(x != Rt) tmp.push_back(x);
            if(y != Rt) tmp.push_back(y);
        }
        return tmp;
    }
    inline int solve(int x, int y) {
        if(x == Rt) {
            if(y == Rt) return 1;
            return 2;
        }
        if(y == x)  return 1;
        if(y == Rt) return 2;
        return 3;
    }
    vector<int> Chx, Chy;
    void work() {
        for(int i = 1; i <= n; ++i) {
            if(deg[i] > 1) {
                Rt = i;
                break;
            }
        }
        int m = read();
        while(m--) {
            int S1 = read(), T1, S2, T2 = read(), op1 = read(), op2 = read(), r = read(), ans = 0;
            if(op1 == 1)    T1 = T2;
            else    T1 = S1;
            if(op2 == 1)    S2 = S1;
            else    S2 = T2;
            Chx.clear(); Chy.clear();
            Chx = calc(S1, T1), Chy = calc(S2, T2);
            for(auto x : Chx) {
                for(auto y : Chy) {
                    if(solve(x, y) <= r)    ++ans;
                }
            }
            printf("%d\n", ans);
        }
        return;
    }
}
void init() {
    for(int i = 0; i <= n + 1; ++i) {
        f[i].vc.clear();
    }
    return;
}
void dfs2(int x, int fa, int rt) {
    f[rt].vc.push_back(x);
    for(int i = head[x]; i; i = nxt[i]) {
        int ed = tail[i];
        if(ed == fa)    continue;
        dfs2(ed, x, rt);
    }
    return;
}
void dfs(int x, int fa) {
    for(int i = head[x]; i; i = nxt[i]) {
        int ed = tail[i];
        if(ed == fa)    continue;
        dfs(ed, x);
    }
    for(int i = head[x]; i; i = nxt[i]) {
        int ed = tail[i];
        if(ed == fa)    continue;
        dfs2(ed, x, x);
    }
    sort(f[x].vc.begin(), f[x].vc.end(), cmp);
    return;
}
int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    Tesc = read(); n = read();
    for(int i = 1; i < n; ++i) {
        int u = read(), v = read();
        add_edge(u, v);
    }
    if(Tesc == 1) {
        Sub1::work();
        return 0;
    }
    for(int i = 1; i <= n; ++i) {
        init();
        dfs(i, 0);
        for(int j = 1; j <= n; ++j) f[0].vc.push_back(j);
        sort(f[0].vc.begin(), f[0].vc.end(), cmp);
        F[i][f[0].vc[0]] = 1;
   //     cout<<f[0].vc[0]<<endl;
        for(int j = 1; j < n; ++j) {
            if(solve(f[f[0].vc[j - 1]], f[f[0].vc[j]]) == 1)  {
                F[i][f[0].vc[j]] = j + 1;
            }
            else {
                F[i][f[0].vc[j]] = F[i][f[0].vc[j - 1]];
            }
        }
   //     for(int j = 1; j <= n; ++j) {
   //         cout<<F[i][j]<<" ";
   //     }
   //     cout<<endl;
    }
    int m = read();
    while(m--) {
        int s = read(), t = read(), op1 = read(), op2 = read(), r = read();
        if(F[s][t] <= r)    printf("1\n");
        else    printf("0\n");
    }
    return 0;
}