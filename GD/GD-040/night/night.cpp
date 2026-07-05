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
const int N = 255;
int tid, n, m, a[N], b[N];
namespace solution0{
    int f[N][N][N][4], g[N][N][N][4], pre[N];
    vector<int> ans;
    void work(int i, int j, int k, int o){
        // if(k > 0)
        // debug("work (%d,%d,%d) o:%d\n", i, j, k, o);
        if(i + j + k == 2) return;
        int t = g[i][j][k][o];
        ans.pb(t);
        if(t == 1){
            if(i == 2){
                if(o == 0) work(j, k + 1, 0, 3);
                if(o == 1) work(j, k + 1, 0, 2);
                if(o == 2) work(j, 1, 0, 3);
                if(o == 3) work(j, 1, 0, 2);
            }else{
                if(o <= 1) work(i - 2, j, k + 1, o);
                else work(i - 2, j, 1, (o ^ 2));
            }
        }else{
            if(k == 2){
                if(o == 0) work(i + 1, j, 0, 2);
                if(o == 1) work(i + 1, j, 0, 3);
                if(o == 2) work(1, j, 0, 3);
                if(o == 3) work(1, j, 0, 2);
            }else{
                if(o <= 1) work(i + 1, j, k - 2, o);
                else work(1, i, j - 2, (o ^ 3));
            }
        }
    }
    void clr(){
        _rep(i, 0, n) _rep(j, 0, n - i) _rep(k, 0, n - i - j) _rep(o, 0, 3) f[i][j][k][o] = g[i][j][k][o] = 0;
        _rep(i, 0, n) pre[i] = 0;
        ans.clear();
    }
    void solve(){
        if(m == n){
            bool ok = 1;
            _rep(i, 1, n) ok &= a[i] == b[i];
            if(ok) puts("Yes\n");
            else puts("No");
        }else if(m == 1){
            int tot = 0;
            _rep(i, 1, n) tot ^= a[i];
            if(tot == b[1]){
                puts("Yes");
                _rep(i, 1, n - 1) writes(1); puts("");
            }else puts("No");
        }else if(m == 2){
            _rep(i, 1, n) pre[i] = pre[i - 1] ^ a[i];
            f[1][1][0][2] = 1;
            _rep(s, 3, n){
                _rep(i, 1, s) _rep(j, 1, s - i){
                    int k = s - i - j;
                    //left
                    if(i == 2){
                        // if(i == 2 && j == 1 && k == 0)
                        if(f[j][k + 1][0][3]) f[i][j][k][0] = 1, g[i][j][k][0] = 1;
                        if(f[j][k + 1][0][2]) f[i][j][k][1] = 1, g[i][j][k][1] = 1;
                        if(!k){
                            if(f[j][1][0][3]) f[i][j][0][2] = 1, g[i][j][0][2] = 1;
                            if(f[j][1][0][2]) f[i][j][0][3] = 1, g[i][j][0][3] = 1;
                        }
                    }else{
                        _rep(o, 0, 1){
                            if(f[i - 2][j][k + 1][o]) f[i][j][k][o] = 1, g[i][j][k][o] = 1;
                        }
                        _rep(o, 2, 3){
                            if(f[i - 2][j][1][o ^ 2]) f[i][j][k][o] = 1, g[i][j][k][o] = 1;
                        }
                    }
                    //right
                    if(k == 2){
                        if(f[i + 1][j][0][2]) f[i][j][k][0] = 1, g[i][j][k][0] = 2;
                        if(f[i + 1][j][0][3]) f[i][j][k][1] = 1, g[i][j][k][1] = 2;
                        if(!i){
                            if(f[1][j][0][3]) f[i][j][0][2] = 1, g[i][j][0][2] = 2;
                            if(f[1][j][0][2]) f[i][j][0][3] = 1, g[i][j][0][3] = 2;
                        }
                    }else{
                        _rep(o, 0, 1){
                            if(f[i + 1][j][k - 2][o]) f[i][j][k][o] = 1, g[i][j][k][o] = 2;
                        }
                        _rep(o, 2, 3){
                            if(f[1][i][j - 2][o ^ 3]) f[i][j][k][o] = 1, g[i][j][k][o] = 2;
                        }
                    }

                }
            }
            // debug("%d\n", f[2][1][0][3]);
            _rep(i, 0, n) _rep(j, 0, n) _rep(k, 0, n) if(i + j + k == n && (i && j && k || i && j) && ans.empty()){
                int cur = pre[i] ^ pre[n] ^ pre[n - k];
                if(cur == b[1] && (pre[n] ^ cur) == b[2]){
                    if(f[i][j][k][0]) work(i, j, k, 0);
                    else if(f[i][j][k][2]) work(i, j, k, 2);
                }else if(cur == b[2] && (pre[n] ^ cur) == b[1]){
                    if(f[i][j][k][1]) work(i, j, k, 1);
                    else if(f[i][j][k][3]) work(i, j, k, 3);
                }
            }
            if(ans.empty()) puts("No");
            else{
                puts("Yes");
                for(auto &i : ans) writes(i); puts("");
            }
            clr();
        }
    }
}
namespace solution1{
    vector<int> ans;
    int p[N];
    bool dfs(int l, int r){
        if(r - l + 1 == m){
            bool ok = 1; _rep(i, 0, m - 1) ok &= p[l + i] == b[i + 1];
            return ok;
        }
        int len = r - l + 1;
        int t = p[r + 1]; p[r + 1] = p[l] ^ p[l + 1];
        if(dfs(l + 2, r + 1)) return ans.pb(1), 1;
        p[r + 1] = t;
        t = p[l - 1], p[l - 1] = p[r] ^ p[r - 1];
        if(dfs(l - 1, r - 2)) return ans.pb(2), 1;
        p[l - 1] = t;
        return 0;
    }
    void solve(){
        _rep(i, 1, n) p[i + 16] = a[i];
        if(dfs(1 + 16, n + 16)){
            puts("Yes");
            reverse(ans.begin(), ans.end());
            for(auto &i : ans) writes(i); puts("");
        }else puts("No");
        ans.clear();
    }
}
int main(){
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    read(tid);
    multitest(){
        read(n, m);
        _rep(i, 1, n) read(a[i]);
        _rep(i, 1, m) read(b[i]);
        if(m == 1 || m == n || m == 2){
            solution0::solve();
            continue;
        }else if(tid <= 2){
            solution1::solve();
        }
    }
    return 0;
}
/*
0 1
3 2
3 4 2
6 3

0 1
7 2
3 3 5 6 1 2 8
11 3
*/