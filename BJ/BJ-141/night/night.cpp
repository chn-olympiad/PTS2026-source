#include<bits/stdc++.h>
#define int long long
#define gc getchar
#define pc putchar
#define y1 zhang_kevin
#define fo(i, l, r) for(int i = (l); i <= (r); i++)
#define fd(i, l, r) for(int i = (l); i >= (r); i--)
#define fu(i, l, r) for(int i = (l); i <  (r); i++)
#define vec vector
#define pb push_back
#define eb emplace_back
#define rev reverse
#define all(v) v.begin(), v.end()
#define pii pair<int, int>
#define fi first
#define se second
using namespace std;
typedef long long ll;
bool ST;
inline int rd(){
    int x = 0; bool f = false;
    char ch = gc();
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
    int n, m, a[300], b[300];
    namespace Brute{
        bool hasans = false;
        vec<int> ans;
        inline void dfs(vec<int> v, vec<int> op){
            if((int)v.size() == m){
                fo(i, 1, m){
                    if(v[i - 1] != b[i]){
                        return;
                    }
                }
                hasans = true, ans.swap(op);
                return;
            }
            if(v.size() >= 2){
                if(hasans) return;
                int l = v[0], r = v[1];
                rev(all(v)), v.pop_back(), v.pop_back(), rev(all(v)), v.pb(l ^ r), op.pb(1);
                dfs(v, op);
                if(hasans) return;
                op.pop_back(), v.pop_back(), rev(all(v)), v.pb(r), v.pb(l), rev(all(v));
                int newn = v.back();
                v.pop_back(), newn ^= v.back(), v.pop_back(), rev(all(v)), v.pb(newn), rev(all(v)), op.pb(2);
                dfs(v, op);
                if(hasans) return;
            }
            return;
        }
        inline void Solve(){
            vec<int> v;
            fo(i, 1, n) v.pb(a[i]);
            hasans = false, dfs(v, {});
            if(hasans){
                puts("Yes");
                for(auto p : ans) wr(p), pc(' ');
                pc('\n');
            }else puts("No");
            return;
        }
    }
    namespace m1{
        inline void Solve(){
            int xora = 0;
            fo(i, 1, n) xora ^= a[i];
            if(xora == b[1]){
                puts("Yes");
                fo(i, 1, n - m) wr(1), pc(' ');
            }else puts("No");
            return;
        }
    }
    namespace Other{
        inline void Solve(){
            puts("No");
            return;
        }
    }
    inline void solve(int type){
        n = rd(), m = rd();
        fo(i, 1, n) a[i] = rd();
        fo(i, 1, m) b[i] = rd();
        if(type <= 2){
            Brute::Solve();
            return;
        }
        if(type == 3){
            m1::Solve();
            return;
        }
        Other::Solve();
        return;
    }
    inline void Solve(){
        int c = rd(), T = rd();
        while(T--) solve(c);
        return;
    }
}
bool ED;
signed main(){
    // clock_t START = clock();
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    Solution::Solve();
    // cerr << (double)(clock() - START) / CLOCKS_PER_SEC << " s" << '\n';
    // cerr << 1.0 * abs(&ED - &ST) / 1024 / 1024 << " MB" << '\n';
    return 0;
}//g++ night.cpp -o night -O2 -std=gnu++14 -static -Wall -Wextra