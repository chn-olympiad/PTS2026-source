#include <bits/stdc++.h>
using namespace std;
#define _for(i, a, b) for(int i = (a); i <= (b); ++i)
#define _rfo(i, a, b) for(int i = (a); i <= (b); --i)
#define FOR(i, a, b) for(int i = (a); i < (b); ++i)
using VI = vector<int>;
const int NN = 1E5 + 5;
bool cmp(int a, int b){return a > b;}
struct V{
    VI A;
    bool operator < (const V &b) const{
        int p = A.size(), q = b.A.size();
        for(int i = 0, j = 0; i < p && j < q; ++i, ++j)
            if(A[i] < b.A[j])  return 1;
            else if(A[i] > b.A[j]) return 0;
        return p < q;
    }
    void St(){sort(begin(A), end(A), cmp);}
    void Out(){
        for(int a : A) cout << a << " ";
        cout << '\n';
    }
}Vs[NN];
map<V, int> Id;
VI G[NN];
int id(V &A){
    if(Id.count(A)) return Id[A];
    ++Id[A];
   // A.Out();
    auto it = Id.find(A);
    int cnt = (it == Id.begin()) ? 0 : prev(it) -> second, tmp = cnt;
    for(; it != Id.end(); ++it) it -> second = ++cnt;
  //  cout << tmp << " " << cnt << "\n";
    return tmp + 1;
}
int x, n;
int Rk[NN];
V& dfs(int u = x, int fa = -1){
    if(G[u].size() == 1 && u != x) return Vs[u].A = {}, Vs[u];
    for(int v : G[u]) if(v != fa) Vs[u].A.emplace_back(id(dfs(v, u)));
    Vs[u].St();
    if(u == x){
        Rk[u] = id(Vs[u]);
        _for(i, 1, n) if(i != x) Rk[i] = Id[Vs[i]];
    }
    return Vs[u];
}
int Fa[NN][20], Tin[NN], Tout[NN], timer = 0;
void dfs0(int u = 1, int fa = 0){
    Tin[u] = ++timer;
    Fa[u][0] = fa;
    _for(h, 1, 18) Fa[u][h] = Fa[Fa[u][h - 1]][h - 1];
    for(int v : G[u]) if(v != fa) dfs0(v, u);
    Tout[u] = ++timer;
}
bool isAc(int u, int v){
    return Tin[u] <= Tin[v] && Tout[v] <= Tout[u];
}
int LCA(int u, int v){
    if(isAc(u, v)) return u;
    if(isAc(v, u)) return v;
    _rfo(h, 18, 0) if(!isAc(Fa[u][h], v)) u = Fa[u][h];
    return Fa[u][0];
}
void wk(int c){
    cin >> n;
    Tout[0] = 1e9;
    FOR(i, 1, n){
        int u, v;
        cin >> u >> v;
        G[u].emplace_back(v), G[v].emplace_back(u);
    }
    if(c == 1){
        int x;
        _for(i, 1, n) if(G[i].size() > 1){x = i;break;}
        int m;
        cin >> m;
        while(m--){
            int s, t, ox, oy, r, res = 0;
            cin >> s >> t >> ox >> oy >> r;
            auto solve = [&](int a, int b){
                if(a == x){
                    if(b == x) ++res;
                    else res += (r > 1);
                }else{
                    if(a == b) ++res;
                    else if(b == x) res += (r > 1);
                    else res += (r > 2);
                }
            };
            int a = s, b = t;
            int l = LCA(s, t);
            do{
                b = t;
                do{
                    solve(a, b);
                    b = Fa[b][0];
                }while(b != Fa[l][0] && oy);
                b = s;
                if(oy) while(b != l){
                    solve(a, b);
                    b = Fa[b][0];
                }
                a = Fa[a][0];
            }while(a != Fa[l][0] && ox);
            if(ox){
                a = t;
                while(a != l && ox){
                    b = t;
                    do{
                        solve(a, b);
                        b = Fa[b][0];
                    }while(b != Fa[l][0] && oy);
                    b = s;
                    if(oy) while(b != l){
                        solve(a, b);
                        b = Fa[b][0];
                    }
                    a = Fa[a][0];
                }
            }
            cout << res << "\n";
        }
        return;
    }
    int m;
    cin >> m;
    _for(i, 1, m){
        int s, t, ox, oy, r, res = 0;
        cin >> s >> t >> ox >> oy >> r;
        int a = s, b, l = LCA(s, t);
        x = a, dfs();
      /*  for(auto &p : Id){
            cout << p.second << ":";
            V tmp = p.first;
            tmp.Out();
        }
       _for(i, 1, n){
            Vs[i].Out();
        }*/
//        _for(i, 1, n) cout << Rk[i] << " ";
        int S = prev(Id.end()) -> second;
        do{
            b = t;
            do{
                res += (Rk[b] >= S + 1 - r), b = Fa[b][0];
            }while(b != Fa[l][0] && oy);
            b = s;
            if(oy) while(b != l) res += (Rk[b] >= S + 1 - r), b = Fa[b][0];
            a = Fa[a][0];
            x = a, dfs();
        }while((a != Fa[l][0]) && ox);
        if(ox){
            a = t;
            x = a, dfs();
            while(a != l && ox);{
                b = t;
                do{
                    res += (Rk[b] >= S + 1 - r), b = Fa[b][0];
                }while(b != Fa[l][0] && oy);
                b = s;
                if(oy) while(b != l) res += (Rk[b] >= S + 1 - r), b = Fa[b][0];
                a = Fa[a][0];
                x = a, dfs();
            }
        }
        cout << res << "\n", Id.clear();
    }
}
int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    int c;
    cin >> c;
    wk(c);
    return 0;
}
