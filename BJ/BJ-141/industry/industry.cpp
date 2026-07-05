#include<bits/stdc++.h>
// #define int long long
#define fo(i, l, r) for(int i = (l); i <= (r); i++)
#define fd(i, l, r) for(int i = (l); i >= (r); i--)
#define fu(i, l, r) for(int i = (l); i <  (r); i++)
#define y1 zhang_kevin
#define pii pair<int, int>
#define fi first
#define se second
#define vec vector
#define pb push_back
#define eb emplace_back
#define all(v) v.begin(), v.end()
#define rev(v) reverse(all(v))
#define gc getchar
#define pc putchar
using namespace std;
bool ST;
inline int rd(){
    int x = 0; bool f = false; char ch = gc();
    while(!isdigit(ch)) f |= ch == '-', ch = gc();
    while(isdigit(ch)) x = (x << 1) + (x << 3) + (ch ^ 48), ch = gc();
    return f ? -x : x;
}
inline void wr(int x){
    if(x < 0) pc('-'), x = -x;
    if(x > 9) wr(x / 10);
    pc(x % 10 + '0');
    return;
}
namespace Solution{
    int n, q;
    vec<int> e[100005];
    namespace Subtask1{
        int rt;
        inline int f(int x, int y){
            int res = 0;
            if(x == rt){
                if(y != rt){
                    res = 1;
                }else res = 0;
            }else{
                if(y == x) res = 0;
                else if(y == rt) res = 1;
                else res = 2;
            }
            return res + 1;
        }
        inline void Solve(){
            fo(i, 1, n){
                if(e[i].size() > 1){
                    rt = i;
                    break;
                }
            }
            q = rd();
            fo(i, 1, q){
                int s = rd(), t = rd(), ox = rd(), oy = rd(), r = rd();
                vec<int> X = {s}, Y = {t};
                if(ox) X.pb(t);
                if(oy) Y.pb(s);
                if(s != rt && t != rt){
                    if(ox) X.pb(rt);
                    if(oy) Y.pb(rt);
                }
                sort(all(X)), sort(all(Y));
                int cnt = 0, lstx = -1, lsty = -1;
                for(auto x : X){
                    if(x != lstx){
                        lsty = -1;
                        for(auto y : Y){
                            if(y != lsty){
                                // if(i == 99981) cerr << "/kk" << '\n';
                                if(f(x, y) <= r){
                                    cnt++;
                                }
                            }
                            lsty = y;
                        }
                    }
                    lstx = x;
                }
                wr(cnt), pc('\n');
            }
            return;
        }
    }
    namespace Subtask2{
        int dep[100005], f[100005][22];
        inline void dfs(int u, int fa){
            dep[u] = dep[fa] + 1, f[u][0] = fa;
            fu(i, 1, 20) f[u][i] = f[f[u][i - 1]][i - 1];
            for(auto v : e[u]) if(v != fa) dfs(v, u);
            return;
        }
        inline int lca(int u, int v){
            if(dep[u] < dep[v]) swap(u, v);
            fd(i, 19, 0) if(dep[f[u][i]] >= dep[v]) u = f[u][i];
            if(u == v) return u;
            fd(i, 19, 0) if(f[u][i] != f[v][i]) u = f[u][i], v = f[v][i];
            return f[u][0];
        }
        inline void Solve(){
            dfs(1, 0);
            q = rd();
            fo(i, 1, q){
                int s = rd(), t = rd(), ox = rd(), oy = rd(), r = rd();
                if(!ox && !oy) wr(s == t);
                else if(!ox || !oy) wr(1);
                else wr(dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1);
                // if(i == 1) cerr << lca(72448, 36223) << '\n';
                pc('\n');
            }
            return;
        }
    }
    namespace Subtask4{
        string a[100005];
        inline bool isleaf(int u, int rt){
            if(u == rt) return n == 1;
            return e[u].size() == 1;
        }
        inline vec<string> get(int u, int fa){
            vec<string> res = {a[u]};
            for(auto v : e[u]) if(v != fa){
                auto ss = get(v, u);
                for(auto p : ss) res.pb(p);
            }
            return res;
        }
        inline vec<string> div(string x){
            vec<string> res;
            x.pop_back(), rev(x), x.pop_back(), rev(x);
            int zuo = 0; string cur = "";
            bool divdh = false;
            for(auto ch : x){
                if(divdh && ch == ','){
                    divdh = false;
                    continue;
                }
                if(ch == '{') zuo++;
                cur += ch;
                if(ch == '}') zuo--;
                if(!zuo){
                    res.pb(cur);
                    cur = "";
                    divdh = true;
                }
            }
            return res;
        }
        inline bool cmp(string x, string y){
            if(x == y) return false;
            if(x == "K") return true;
            if(y == "K") return false;
            vec<string> X = div(x), Y = div(y);
            sort(all(X), cmp), sort(all(Y), cmp);
            int p = X.size(), q = Y.size();
            fo(i, 1, min(p, q)){
                if(cmp(X[i - 1], Y[i - 1])) return true;
                if(cmp(Y[i - 1], X[i - 1])) return false;
            }
            return p > q;
        }
        inline bool cmp2(string x, string y){
            if(x == y) return false;
            if(x == "K") return false;
            if(y == "K") return true;
            vec<string> X = div(x), Y = div(y);
            sort(all(X), cmp2), sort(all(Y), cmp2);
            int p = X.size(), q = Y.size();
            fo(i, 1, min(p, q)){
                if(cmp2(X[i - 1], Y[i - 1])) return true;
                if(cmp2(Y[i - 1], X[i - 1])) return false;
            }
            return p > q;
        }
        inline void dfs(int u, int fa, int rt){
            if(isleaf(u, rt)){
                a[u] = "K";
                return;
            }
            for(auto v : e[u]) if(v != fa) dfs(v, u, rt);
            vec<string> sons;
            for(auto v : e[u]) if(v != fa){
                auto res = get(v, u);
                for(auto p : res) sons.pb(p);
            }
            sort(all(sons), cmp);
            a[u] = "{"; for(auto p : sons) a[u].append(p), a[u] += ',';
            a[u][a[u].length() - 1] = '}';
            return;
        }
        inline int f(int rt, int x){
            fo(i, 1, n) a[i] = "";
            dfs(rt, 0, rt);
            // fo(i, 1, n) cerr << i << ' ' << a[i] << '\n';
            int res = 0;
            fo(z, 1, n){
                // if(rt == x){
                //     if(cmp2(a[z], a[x])){
                //         cerr << a[z] << ' ' << a[x] << '\n';
                //     }
                // }
                res += cmp2(a[z], a[x]);
                // if(cmp(a[x], a[z])) cerr << z << '\n';
            }// exit(0);
            return res + 1;
        }
        inline void Solve(){
            q = rd();
            // cerr << cmp("K", "{K,{K}}") << '\n';
            // cerr << cmp("{K}", "{K,{K}}") << '\n';
            // cerr << cmp("{K,{K}}", "{K,{K}}") << '\n';
            // cerr << f(1, 1) << ' ' << f(1, 2) << ' ' << f(1, 3) << '\n';
            while(q--){
                int s = rd(), t = rd(), ox = rd(), oy = rd(), r = rd();
                wr(f(s, t) <= r), pc('\n');
            }
            return;
        }
    }
    inline void Solve(){
        int c = rd();
        n = rd(); fu(i, 1, n){
            int u = rd(), v = rd();
            e[u].pb(v), e[v].pb(u);
        }
        if(c == 1){
            Subtask1::Solve();
            return;
        }
        if(c == 2){
            Subtask2::Solve();
            return;
        }
        Subtask4::Solve();
        return;
    }
}
bool ED;
signed main(){
    // clock_t START = clock();
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    Solution::Solve();
    // cerr << 1.0 * abs(clock() - START) / CLOCKS_PER_SEC << " s" << '\n';
    // cerr << 1.0 * abs(&ED - &ST) / 1024 / 1024 << " MB" << '\n';
    return 0;
}//g++ industry.cpp -o industry -std=gnu++14 -O2 -static -Wall -Wextra