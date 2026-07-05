#include <bits/stdc++.h>
#define _rep(i, x, y) for(int i = x; i <= y; ++i)
#define _req(i, x, y) for(int i = x; i >= y; --i)
#define fi first
#define se second
#define pb push_back
#define mst(f, i) memset(f, i, sizeof f)
#define debug(...) fprintf(stderr, __VA_ARGS__), fflush(stderr)
using namespace std;
typedef long long ll;
typedef pair<int, int> PII;
namespace fastio{
    template<typename T> inline void read(T &t){
        T x = 0, f = 1;
        char c = getchar();
        while(!isdigit(c)){
            if(c == '-') f = -f;
            c = getchar();
        }
        while(isdigit(c)) x = x * 10 + c - '0', c = getchar();
        t = x * f;
    }
    template<typename T, typename ... Args> inline void read(T &t, Args &...args){
        read(t), read(args...);
    }
    void write(int x){printf("%d", x);}
    void writes(int x){printf("%d ", x);}
    void writeln(int x){printf("%d\n", x);}
    void write(ll x){printf("%lld", x);}
    void writes(ll x){printf("%lld ", x);}
    void writeln(ll x){printf("%lld\n", x);}
}
using namespace fastio;
#define multitest() int T; read(T); _rep(tCase, 1, T)
const int N = 205, M = 3005;
int tid, n, k, a[N];
char s[N];
int ans[100005];
namespace solution0{
    int lim, len, c[N];
    bool check(){
        int cnt = 0;
        bool flag = 0;
        _rep(i, 1, len){
            int pos = 1, ok = 0;
            _rep(j, i, len){
                if(pos > n) break;
                if(c[j] > a[pos]) break;
                if(c[j] < a[pos]){
                    cnt += len - j + 1;
                    break;
                }
                pos++;
                if(pos <= n) cnt++;
                flag |= pos == n + 1;
            }
        }
        return cnt == k && flag;
    }
    bool ok;
    bool dfs(int u){
        len = u - 1;
        if(check()){
            ok = 1;
            _rep(i, 1, len) ans[i] = c[i];
            return 1;
        }
        if(u > lim) return 0;
        c[u] = 0;
        if(dfs(u + 1)) return 1;
        c[u] = 1;
        if(dfs(u + 1)) return 1;
        return 0;
    }
    void work(){
        lim = 15, ok = 0;
        dfs(1);
        if(!ok) puts("Impossible");
        else{
            // debug("len:%d\n", len);
            _rep(i, 1, len) putchar(ans[i] + '0'); puts("");
        }
    }
}
// bool check(int len){
//     int cnt = 0;
//     bool flag = 0;
//     _rep(i, 1, len){
//         int pos = 1, ok = 0;
//         _rep(j, i, len){
//             if(pos > n) break;
//             if(ans[j] > a[pos]) break;
//             if(ans[j] < a[pos]){
//                 cnt += len - j + 1;
//                 break;
//             }
//             pos++;
//             if(pos <= n) cnt++;
//             flag |= pos == n + 1;
//         }
//     }
//     return cnt == k && flag;
// }
namespace solution1{
    int lim;
    vector<vector<short> > f[4005], g[4005];
    int nxt[N], cnt[N][2], p[N][2];
    void init(int o){
        f[o].resize(n + 2, vector<short>(k + 1, 0));
        g[o].resize(n + 2, vector<short>(k + 1, 0));
    }
    void clr(){
        _rep(i, 0, lim) f[i].clear(), g[i].clear();
        _rep(i, 0, n){
            nxt[i] = 0;
            _rep(j, 0, 1) cnt[i][j] = p[i][j] = 0;
        }
        lim = 0;
    }
    void solve(){
        lim = k / n * 2 + n + 10;
        init(0);
        f[0][0][0] = 1;
        _rep(i, 0, n) cnt[i][1] = 0, cnt[i][0] = min(i + 1, n - 1);
        int len = 0, t = 0;
        bool ok = 0;
        // debug("eee\n");
        _rep(i, 0, lim){
            _rep(j, 0, n) if(g[i][j][k]){len = i, t = j, ok = 1; break;}
            if(ok) break;
            if(i == lim) break;
            init(i + 1);
            _rep(j, 0, n){
                _rep(t, 0, k - 1){
                    if(f[i][j][t]){
                        if(t + cnt[j][0] <= k){
                            if(j + 1 >= n) g[i + 1][min(j + 1, n)][t + cnt[j][0]] = ((j + 1) << 2);
                            else f[i + 1][min(j + 1, n)][t + cnt[j][0]] = ((j + 1) << 2);
                        }
                        f[i + 1][0][t] = ((j + 1) << 2) | 1; 
                    }
                    if(g[i][j][t]){
                        if(t + cnt[j][0] <= k) g[i + 1][min(j + 1, n)][t + cnt[j][0]] = ((j + 1) << 2) | 2;
                        g[i + 1][0][t] = ((j + 1) << 2) | 2 | 1; 
                    }
                }
            }
        }
        if(!ok) puts("Impossible");
        else{
            int o = 1, u = k;
            _req(i, len, 1){
                if(o){
                    ans[i] = g[i][t][u] & 1;
                    o = (g[i][t][u] >> 1) & 1;
                    t = (g[i][t][u] >> 2) - 1;
                    u -= cnt[t][ans[i]];
                }else{
                    ans[i] = f[i][t][u] & 1;
                    o = (f[i][t][u] >> 1) & 1;
                    t = (f[i][t][u] >> 2) - 1;
                    u -= cnt[t][ans[i]];
                }
            }
            // if(!check(len)){
            //     debug("wrong\n");
            // }
            _rep(i, 1, len) putchar(ans[i] + '0'); puts("");
            // debug("len:%d\n", len);
        }
        // mem();
        clr();
    }
}
namespace solution2{
    int lim;
    bitset<2005> f[205][205][55], g[205][205][55];
    int nxt[N], cnt[N][2], cnt2[N][2], p[N][2];
    void clr(){
        _rep(i, 0, lim) _rep(j, 0, lim) _rep(k, 0, n) f[i][j][k].reset(), g[i][j][k].reset();
        _rep(i, 0, n){
            nxt[i] = 0;
            _rep(j, 0, 1) cnt[i][j] = p[i][j] = cnt2[i][j] = 0;
        }
        lim = 0;
    }
    void solve(){
        lim = 200;
        for(int i = 2, j = 0; i <= n; ++i){
            while(j && a[j + 1] != a[i]) j = nxt[j];
            if(a[j + 1] == a[i]) j++;
            nxt[i] = j;
        }
        _rep(i, 0, n){
            _rep(j, 0, 1){
                for(int t = i; ; t = nxt[t]){
                    cnt[i][j] += t < n && a[t + 1] > j || t < n - 1 && a[t + 1] == j;
                    cnt2[i][j] += t < n && a[t + 1] > j;
                    if(!t) break;
                }
                int t = i; if(t == n) t = nxt[t];
                while(t && a[t + 1] != j) t = nxt[t];
                if(a[t + 1] == j) t++;
                p[i][j] = t;
            }
        }
        f[0][0][0][0] = 1;
        int len = 0, t = 0, y = 0, u = 0;
        bool ok = 0;
        _rep(i, 0, lim){
            _rep(x, 0, i){
                _rep(j, 0, n) if(g[i][x][j][k]){len = i, t = j, y = x, u = k, ok = 1; break;}
                if(ok) break;
            }
            if(ok) break;
            if(i == lim) break;
            _rep(x, 0, i){
                _rep(j, 0, n){
                    _rep(op, 0, 1){
                        if(p[j][op] == n){
                            g[i + 1][x + cnt2[j][op]][p[j][op]] |= f[i][x][j] << x + cnt[j][op];
                        }else{
                            f[i + 1][x + cnt2[j][op]][p[j][op]] |= f[i][x][j] << x + cnt[j][op];
                        }
                        g[i + 1][x + cnt2[j][op]][p[j][op]] |= g[i][x][j] << x + cnt[j][op];
                    }
                }
            }
        }
        if(!ok) puts("Impossible");
        else{
            int o = 1;
            _req(i, len, 1){
                bool flag = 0;
                if(o){
                    _rep(x, 0, i - 1) if(!flag) _rep(j, 0, n) if(!flag) _rep(op, 0, 1){
                        int v = u - cnt[j][op] - x;
                        if(t == p[j][op] && p[j][op] == n && v >= 0 && v < k && x + cnt2[j][op] == y && f[i - 1][x][j][v]){
                            ans[i] = op, flag = 1;
                            y = x, u = v, t = j, o = 0;
                            break;
                        }
                        if(t == p[j][op] && v >= 0 &&v < k && x + cnt2[j][op] == y && g[i - 1][x][j][v]){
                            ans[i] = op, flag = 1;
                            y = x, u = v, t = j;
                            break;
                        }
                    }
                }else{
                    _rep(x, 0, i - 1) if(!flag) _rep(j, 0, n) if(!flag) _rep(op, 0, 1){
                        int v = u - cnt[j][op] - x;
                        if(t == p[j][op] && p[j][op] != n && v >= 0 && v < k && x + cnt2[j][op] == y && f[i - 1][x][j][v]){
                            ans[i] = op, flag = 1;
                            y = x, u = v, t = j;
                            break;
                        }
                    }
                }
            }
            // if(!check(len)){
            //     debug("wrong\n");
            // }
            _rep(i, 1, len) putchar(ans[i] + '0'); puts("");
        }
        clr();
    }
}
int main(){
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    read(tid);
    multitest(){
        read(n, k), scanf("%s", s + 1);
        _rep(i, 1, n) a[i] = s[i] - '0';
        bool sol1 = 1, sol2 = 1;
        _rep(i, 1, n) sol1 &= a[i] == 0;
        if(tid <= 3){
            solution0::work();
        }else if(tid <= 6 || sol1){
            solution1::solve();
        }else{
            solution2::solve();
        }
        // mem();
        // debug("------------\n");
    }
    return 0;
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100

10
Impossible
0101
011100
001100


0 1
3 9
101

4 5
7 2000
0000000
46 964
0000000000000000000000000000000000000000000000
6 2000
000000
47 296
00000000000000000000000000000000000000000000000
46 459
0000000000000000000000000000000000000000000000

*/