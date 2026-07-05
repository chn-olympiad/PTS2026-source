#include <bits/stdc++.h>

using namespace std;
namespace my_std{
#define rp(i, a, b) for (int i = (a); i <= (b); ++i)
    void Ios(){ cin.tie(nullptr)->ios::sync_with_stdio(false); }
    void Fro(string __name){ if (__name != ""){ assert(freopen((__name + ".in").c_str(), "r", stdin)), assert(freopen((__name + ".out").c_str(), "w", stdout)); } }
#define cp(a, b) make_pair(a, b)
#define fi first
#define se second
    template <class A, class B> ostream &operator <<(ostream& ot, const pair<A,B> &a){ return ot << '(' << a.fi << ',' << a.se << ')'; }
#define vec vector
#define pb(...) emplace_back(__VA_ARGS__)
#define all(a) begin(a), end(a)
#define sz(a) ((int)((a).size()))
    template <class A> ostream &operator <<(ostream& ot, const vec<A> &a){ size_t count = 0; ot << '['; for (auto &inr : a){ ot << (count++ ? "," : "") << inr; } return ot << ']'; }
#ifdef Local
    template <class... Args> void OTT(Args... args){ size_t count = 0; ((cerr << (count++ ? "," : "") << args), ...); }
    #define dbg(...) cerr << " #: " << __LINE__ << " @: " << __func__ << " [", OTT(#__VA_ARGS__), cerr << "] = {", OTT(__VA_ARGS__), cerr << "}\n" 
#else
    #define dbg(...) void(0);
#endif
}using namespace my_std;

namespace bl{
    int n, k;
    string s, t;
    void sol(){
        cin >> n >> k;
        cin >> s;
        for (int len = n; len <= 15; ++len){
            for (int S = 0; S < (1 << len); ++S){
                t = "";
                rp (i, 1, len) if (S >> i - 1 & 1) t.append(1, '1'); else t.append(1, '0');
                bool f = 0;
                for (int l = 1; l + n - 1 <= len; ++l){
                    if (t.substr(l - 1, n) == s){ f = 1; break; }
                }
                if (!f) continue;
                int js = 0;
                rp (l, 0, len - 1){
                    rp (r, l, len - 1){
                        if (t.substr(l, r - l + 1) < s){
                            // dbg(l, r, t, t.substr(l, r - l + 1), s);
                            ++js;
                        }
                    }
                }
                if (js == k){
                    cout << t << '\n';
                    return;                        
                }
            }
        }
        cout << "Impossible\n";
    }
}
namespace B{
    int n, k;
    string s;
    const int _n = 2500;
    int f[_n + 3], g[_n + 3][_n + 3];
    void sol(){
        cin >> n >> k;
        cin >> s;
        if (n == 1){
            if (k == 0){
                cout << s << '\n';
            } else{
                cout << "Impossible" << '\n';            
            }
            return;
        }
        int len = n;
        while (1){
            int x = (2 * len - n + 2) * (n - 1) / 2;
            f[len] = x;
            ++len;
            if (len > _n) break;
        }
        f[n] = n * (n + 1) / 2 - 1;
        rp (i, 1, n - 1) f[i] = i * (i + 1) / 2;
        // dbg(vec<int>(f + 1, f + 501));
        for (int i = 0; i <= _n; ++i) fill(g[i], g[i] + k + 1, (int)1e9);
        g[0][0] = -1;
        for (int i = 1; i <= _n; ++i){
            copy(g[i - 1], g[i - 1] + k + 1, g[i]);
            for (int j = f[i]; j <= k; ++j){
                g[i][j] = min(g[i][j], g[i][j - f[i]] + i + 1);    
            }
        }        
        if (g[_n][k] == (int)1e9){
            cout << "Impossible" << '\n';  
        } else{
            string t = "";
            bool h = 0;
            for (int i = _n; i >= 1; --i){
                while (k - f[i] >= 0 && g[i][k] - i - 1 == g[i][k - f[i]]){
                    if (i >= n) h = 1;
                    if (t != "") t.append(1, '1');
                    t.append(i, '0');
                    k -= f[i];
                }
                if (!k) break;
            }
            if (!h){
                cout << "Impossible" << '\n';
            } else{
                cout << t << '\n';
            }
        }
    }
}

signed main(){
    Ios(), Fro("string");
    int C, Tn; cin >> C >> Tn;
    rp (T, 1, Tn){
        if (!C) bl::sol();
        if (1 <= C && C <= 3) bl::sol();
        if (4 <= C && C <= 6) B::sol();
    }
}