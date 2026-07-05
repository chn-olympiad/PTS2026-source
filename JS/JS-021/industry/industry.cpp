#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;

int n;
int u[100005], v[100005];
vector <int> e[100005];
vector <int> ch[100005];

namespace P1{
    int deg[100005];
    int core;
    void solve(){
        cin >> n;
        for (int i = 0; i < n - 1; i++){
            cin >> u[i] >> v[i];
            deg[u[i]]++;
            deg[v[i]]++;
        }
        for (int i = 1; i <= n; i++) if (deg[i] == n - 1){
            core = i;
            break;
        }
        int q; cin >> q;
        while (q--){
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            if (s == t){
                cout << (1 <= r) << endl;
                continue;
            }
            vector <int> X;
            if (ox == 0) X.push_back(s);
            else{
                X.push_back(s);
                X.push_back(t);
                if (s != core and t != core) X.push_back(core);
            }
            vector <int> Y;
            if (oy == 0) Y.push_back(t);
            else{
                Y.push_back(s);
                Y.push_back(t);
                if (s != core and t != core) Y.push_back(core);
            }
            int ans = 0;
            for (auto x: X){
                for (auto y: Y){
                    int f;
                    if (x == core){
                        f = (y == core? 1: 2);
                    } else {
                        f = (y == x? 1: (y == core? 2: 3));
                    }
                    ans += (f <= r);
                }
            }
            cout << ans << "\n";
        }
    }
}
int p[100005][17];
int dep[100005];
int lca(int s, int t){
    if (dep[s] > dep[t]) swap(s, t);
    for (int i = 16; i >= 0; i--){
        if (dep[p[t][i]] >= dep[s]) t = p[t][i];
    }
    if (s == t) return s;
    for (int i = 16; i >= 0; i--){
        if (p[s][i] != p[t][i]) s = p[s][i], t = p[t][i];
    }
    return p[s][0];
}
namespace P2{
    void dfs(int u, int par){
        for (auto v: e[u]) if (v != par){
            dep[v] = dep[u] + 1;
            p[v][0] = u;
            for (int i = 0; i < 16; i++) p[v][i + 1] = p[p[v][i]][i];
            dfs(v, u);
        }
    }
    void solve(){
        cin >> n;
        for (int i = 0; i < n - 1; i++){
            cin >> u[i] >> v[i];
            e[u[i]].push_back(v[i]);
            e[v[i]].push_back(u[i]);
        }
        dep[1] = 1;
        dfs(1, -1);
        int q; cin >> q;
        while (q--){
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            if (s == t){
                cout << (1 <= r) << endl;
                continue;
            }
            if (ox == 0 and oy == 0){
                cout << 0 << endl;
            } else if (ox == 1 and oy == 1){
                cout << dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1 << endl;
            } else {
                cout << 1 << endl;
            }
        }
    }
}

int ans[100005];

int val[200005];
void add(int x, int v){
    for (int i = x + 1; i <= 2 * n; i += (i&-i)) val[i] += v;
}
int get(int x){
    int res = 0;
    for (int i = x; i; i -= (i&-i)) res += val[i];
    return res;
}

namespace P3{
    int dist1[100005], dist2[100005];
    int mx[100005];
    int ord[100005], id[100005], idnow[100005];
    int used;
    vector <int> code[100005];

    int q;
    struct Q{
        int s, t, oy, r, id;
    };
    vector <Q> qurs[100005];

    void bfs(int u, int par, int *dist){
        for (auto v: e[u]) if (v != par){
            dist[v] = dist[u] + 1;
            bfs(v, u, dist);
        }
    }
    void longchain(int u, int par){
        for (auto v: e[u]) if (v != par){
            p[v][0] = u;
            dep[v] = dep[u] + 1;
            for (int i = 0; i < 16; i++) p[v][i + 1] = p[p[v][i]][i];
            ch[u].push_back(v);
            longchain(v, u);
        }
        if (ch[u].empty()){
            mx[u] = 0;
            return ;
        }
        sort(ch[u].begin(), ch[u].end(), [&](int a, int b){
            return mx[a] > mx[b];
        });
        mx[u] = mx[ch[u][0]] + 1;
    }
    void calc(int u, int par, int idnxt){
        for (auto qur: qurs[u]){
            if (qur.oy == 0){
                int res = get(idnow[qur.t]) + 1;
                ans[qur.id] = (res <= qur.r);
            } else {
                int l = lca(qur.t, u);
                if (get(idnow[qur.t]) + 1 <= qur.r){
                    ans[qur.id] = dep[qur.t] + dep[u] - 2 * dep[l] + 1;
                } else if (get(idnow[l]) + 1 <= qur.r){
                    ans[qur.id] += dep[u] - dep[l];
                    int x = qur.t;
                    for (int i = 16; i >= 0; i--){
                        if (dep[p[x][i]] >= dep[l] and get(idnow[p[x][i]]) + 1 > qur.r){
                            x = p[x][i];
                        }
                    }
                    ans[qur.id] += dep[x] - dep[l];
                } else {
                    int x = u;
                    for (int i = 16; i >= 0; i--){
                        if (dep[p[x][i]] >= dep[l] and get(idnow[p[x][i]]) + 1 <= qur.r){
                            x = p[x][i];
                        }
                    }
                    ans[qur.id] += dep[u] - dep[x] + 1;
                }
            }
        }
        for (auto v: ch[u]){
            add(idnow[v], -1);
            idnow[v] = idnxt;
            add(idnow[v], 1);
            calc(v, u, idnxt - 1);
            add(idnow[v], -1);
            idnow[v] = 2 * n - id[v] - 1;
            add(idnow[v], 1);
        }
    }
    void solve(){
        cin >> n;
        for (int i = 0; i < n - 1; i++){
            cin >> u[i] >> v[i];
            e[u[i]].push_back(v[i]);
            e[v[i]].push_back(u[i]);
        }

        dist2[1] = 0;
        bfs(1, -1, dist2);
        int e1 = 1;
        for (int i = 1; i <= n; i++) if (dist2[i] > dist2[e1]){
            e1 = i;
        }
        dist1[e1] = 0;
        bfs(e1, -1, dist1);
        int e2 = 1;
        for (int i = 1; i <= n; i++) if (dist1[i] > dist1[e2]){
            e2 = i;
        }
        dist2[e2] = 0;
        bfs(e2, -1, dist2);
        int dia = dist1[e2];
        int md;
        for (int i = 1; i <= n; i++){
            if (dist1[i] == dia / 2 and dist2[i] == (dia + 1) / 2){
                md = i;
                break;
            }
        }
        dep[md] = 1;
        longchain(md, -1);
        for (int i = 1; i <= n; i++) ord[i - 1] = i;
        sort(ord, ord + n, [&](int a, int b){
            return mx[a] < mx[b];
        });
        for (int i = 0, j = 0; j < n; i = j){
            while (j < n and mx[ord[i]] == mx[ord[j]]){
                for (auto v: ch[ord[j]]){
                    code[ord[j]].push_back(id[v]);
                }
                sort(code[ord[j]].rbegin(), code[ord[j]].rend());
                j++;
            }
            sort(ord + i, ord + j, [&](int a, int b){
                return code[a] < code[b];
            });
            for (int k = i; k < j; k++){
                id[ord[k]] = (k == i or code[ord[k - 1]] != code[ord[k]]? used++: id[ord[k - 1]]);
            }
        }
        for (int i = 1; i <= n; i++){
            idnow[i] = 2 * n - id[i] - 1;
            add(idnow[i], 1);
        }

        cin >> q;
        for (int i = 0; i < q; i++){
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            qurs[s].push_back(Q{s, t, oy, r, i});
        }

        calc(md, -1, n - 1);

        for (int i = 0; i < q; i++){
            cout << ans[i] << endl;
        }
    }
}

int main(){
    assert(freopen("industry.in", "r", stdin));
    assert(freopen("industry.out", "w", stdout));

    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int c; cin >> c;
    if (c == 1) P1::solve();
    else if (c == 2) P2::solve();
    else if (c <= 14) P3::solve();

    return 0;
}
//chennie bless me