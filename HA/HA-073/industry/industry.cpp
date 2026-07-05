#include<bits/stdc++.h>
using namespace std;
auto IN = freopen("industry.in", "r", stdin);
auto OUT = freopen("industry.out", "w", stdout);
int mread(){
    int x = 0, f = 1;
    char c = getchar();
    while(c < '0' || c > '9'){
        if(c == '-'){
            f = -1;
        }
        c = getchar();
    }
    while(c >= '0' && c <= '9'){
        x = x * 10 + (c - '0');
        c = getchar();
    }
    return x * f;
}
const int N = 1e5 + 5;
int SID = mread();
int n = mread(), q;
vector<int> v[N];
int fa[N][25], d[N];
void dfs1(int x, int fa2){
    d[x] = d[fa2] + 1;
    fa[x][0] = fa2;
    for(int i = 1; i <= 20; i ++){
        fa[x][i] = fa[fa[x][i - 1]][i - 1];
    }
    for(int y : v[x]){
        if(y == fa2){
            continue;
        }
        dfs1(y, x);
    }
    return;
}
int siz[N];
void dfs3(int x, int fa2){
    siz[x] = 1;
    for(int y : v[x]){
        if(y == fa2){
            continue;
        }
        dfs3(y, x);
        siz[x] += siz[y];
    }
    return;
}
int lca(int x, int y){
    if(d[x] < d[y]){
        swap(x, y);
    }
    for(int i = __lg(d[x] - d[y]); i >= 0; i --){
        if(d[fa[x][i]] >= d[y]){
            x = fa[x][i];
        }
    }
    if(x == y){
        return x;
    }
    for(int i = __lg(d[x]); i >= 0; i --){
        if(fa[x][i] != fa[y][i]){
            x = fa[x][i], y = fa[y][i];
        }
    }
    return fa[x][0];
}
int dis(int x, int y){
    return d[x] + d[y] - 2 * d[lca(x, y)] + 1;
}
void solve1(){
    int rt = 1;
    while(v[rt].size() != n - 1){
        rt ++;
    }
    while(q --){
        int s = mread(), t = mread(), ox = mread(), oy = mread(), r = mread();
        if(r >= 3){
            cout << (ox ? dis(s, t) : 1) * (oy ? dis(s, t) : 1) << "\n";
        }
        else if(r == 2){
            if(s == t){
                cout << "1\n";
                continue;
            }
            int len = 1 + (s != rt) + (t != rt);
            assert(len == 2 || len == 3);
            int ans = 0;
            for(int i = 1; i <= len; i ++){
                for(int j = 1; j <= len; j ++){
                    if(ox == 0 && ((s == rt && i != 1) || (s != rt && i != 2))){
                        continue;
                    }
                    if(oy == 0 && ((t == rt && j != 1) || (t != rt && j != len))){
                        continue;
                    }
                    if(i == 1 || j == 1 || i == j){
                        ans ++;
                    }
                }
            }
            cout << ans << "\n";
        }
        else{
            if(!ox && !oy){
                cout << (s == t) << "\n";
            }
            else if(!ox || !oy){
                cout << "1\n";
            }
            else{
                cout << dis(s, t) << "\n";
            }
        }
    }
}
void solve2(){
    while(q --){
        int s = mread(), t = mread(), ox = mread(), oy = mread(), r = mread();
        if(!ox && !oy){
            cout << (s == t) << "\n";
        }
        else if(!ox || !oy){
            cout << "1\n";
        }
        else{
            cout << dis(s, t) << "\n";
        }
    }
    return;
}
__int128 f[N], s[N];
void dfs2(int x, int fa){
    f[x] = 0;
    s[x] = 0;
    for(int y : v[x]){
        if(y == fa){
            continue;
        }
        dfs2(y, x);
        f[x] += s[y];
        s[x] += s[y];
    }
    if(f[x] == 0){
        s[x] = 1;
        return;
    }
    else{
        s[x] += f[x];
    }
}
void solve58(){
    while(q --){
        int s = mread(), t = mread(), ox = mread(), oy = mread(), r = mread();
        dfs2(s, 0);
        int sum = 1;
        for(int i = 1; i <= n; i ++){
            if(f[t] < f[i]){
                sum ++;
            }
        }
        cout << (sum <= r) << "\n";
    }
    return;
}
void solve34(){
    vector<int> w(N);
    if(n <= 500){
        while(q --){
            int s = mread(), t = mread(), ox = mread(), oy = mread(), r = mread();
            dfs2(s, 0);
            int sum = 1;
            for(int i = 1; i <= n; i ++){
                if(f[t] < f[i]){
                    sum ++;
                }
            }
            cout << (sum <= r) << "\n";
        }
    }
    else{
        dfs3(1, 0);
        while(q --){
            int s = mread(), t = mread(), ox = mread(), oy = mread(), r = mread();
            int ma = 0;
            for(int y : v[s]){
                if(fa[y][0] == s){
                    w[y] = siz[y];
                }
                else{
                    w[y] = n - siz[s];
                }
                ma = max(ma, w[y]);
            }
            if(w[t] == 0){
                cout << "0\n";
                continue;
            }
            cout << (s == t || w[t] == ma) << "\n";
        }
    }
    return;
}
signed main(){
    for(int i = 1, x, y; i < n; i ++){
        x = mread(), y = mread();
        v[x].push_back(y), v[y].push_back(x);
    }
    dfs1(1, 0);
    q = mread();
    if(SID == 1){
        solve1();
    }
    else if(SID == 2){
        solve2();
    }
    else if(SID >= 5 && SID <= 8){
        solve58();
    }
    else if(SID >= 3 && SID <= 4){
        solve34();
    }
    return 0;
}