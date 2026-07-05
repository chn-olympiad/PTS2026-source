#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define ld long double
#define N (int)(1e5 + 5)
#define M (int)(1e6 + 5)
#define inf (int)(1e9)
#define mod (int)(1e9 + 7)
#define qwe(i, l, r) for(int i = l; i <= r; i++)
#define ewq(i, r, l) for(int i = r; i >= l; i--)
#define P pair<int, int>
#define MP make_pair
#define fi first
#define se second
using namespace std;
int Case, T = 1;
inline int read(){
    int x = 0, f = 1;
    char ch = getchar();
    while(ch < '0' || '9' < ch){
        f = ch == '-' ? -f : f;
        ch = getchar();
    }
    while('0' <= ch && ch <= '9'){
        x = (x << 1) + (x << 3) + (ch ^ 48);
        ch = getchar();
    }
    return x * f;
}
int n, u, v, x, m, s, t, ox, oy, r, c1, c2, ans;
int deg[N], a1[N], a2[N];
vector<int>G[N];
bool check(int u, int v){
//    printf("%d %d\n", u, v);
    if(u == x) return v == x ? r >= 1 : r >= 2;
    else{
        if(v == u) return r >= 1;
        return v == x ? r >= 2 : r >= 3;
    }
}
void Solve(){
    n = read();
    if(0 <= Case && Case <= 1){
        qwe(i, 1, n - 1){
            u = read(), v = read(), deg[u]++, deg[v]++;
            if(deg[u] > 1) x = u;
            if(deg[v] > 1) x = v;
        }
//        printf("%d\n", x);
        m = read();
        while(m--){
            s = read(), t = read(), ox = read(), oy = read(), r = read();
            c1 = c2 = ans = 0;
            if(!ox) a1[++c1] = s;
            else{
                if(s == x || t == x) a1[++c1] = s, a1[++c1] = t;
                else a1[++c1] = s, a1[++c1] = t, a1[++c1] = x;
            }
            if(!oy) a2[++c2] = t;
            else{
                if(s == x || t == x) a2[++c2] = s, a2[++c2] = t;
                else a2[++c2] = s, a2[++c2] = t, a2[++c2] = x;
            }
            qwe(i, 1, c1) qwe(j, 1, c2) ans += check(a1[i], a2[j]);
            printf("%d\n", ans);
        }
    }

}
int main(){
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    Case = read();
//    T = read();
    while(T--) Solve();
    return 0;
}
/*

Makka pakka :D
*/
