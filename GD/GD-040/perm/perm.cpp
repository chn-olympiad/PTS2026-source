#include <bits/stdc++.h>
#include "perm.h"
#define _rep(i, x, y) for(int i = x; i <= y; ++i)
#define _req(i, x, y) for(int i = x; i >= y; --i)
#define pb push_back
#define fi first
#define se second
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
const int N = 3e4 + 5;
int n, pre[N], suf[N], p[N];
void init(int c, int t){

}
int ask(int l, int r){
    return min(pre[r], suf[l]);
}
vector<int> perm(int _n){
    n = _n;
    suf[0] = pre[n - 1] = n;
    int l = -1, r = -1;
    _rep(i, 1, n - 1){
        suf[i] = query(i, n - 1);
        if(!suf[i]){l = r = i - 1; break;}
    }
    _rep(i, l, n - 2) pre[i] = query(0, i);
    int lst = 0; stack<int> st;
    while(lst < n - 1){
        if(pre[r] > lst + 1){
            while(suf[l] <= lst + 1){
                if(suf[l - 1] <= lst + 1) st.push(l - 1);
                l--;
            }
            p[l] = ++lst; 
        }else{
            while(pre[r] <= lst + 1){
                if(pre[r + 1] <= lst + 1) st.push(r + 1);
                r++;
            }
            p[r] = ++lst;
        }
        int t = ask(l, r);
        _rep(i, lst + 1, t - 1) p[st.top()] = i, st.pop();
        lst = t - 1;
    }
    vector<int> ans;
    _rep(i, 0, n - 1) ans.pb(p[i]);
    _rep(i, 0, n) pre[i] = suf[i] = p[i] = 0;
    return ans;
}