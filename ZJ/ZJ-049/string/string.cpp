#include <bits/stdc++.h>
using namespace std;
int c;
int n, k; string ss;
bool s[210];
namespace S1 {
    int cal(bool *a, bool *b, int n, int m){
        // for (int i = 0; i < n; ++i)clog << a[i]; clog << "::";
        // for (int i = 0; i < m; ++i)clog << b[i]; clog << "=";
        int cc = 0;
        for (int l = 0; l < m; ++l){
            for (int i = 0; i < m - l; ++i){
                if (i == n || b[l + i] > a[i])break;
                if (b[l + i] < a[i]){
                    cc += m - l - i;
                    // clog << l << "~" << l + i << ":" << m - 1 << ",";
                    break;
                }
                if (i < n - 1)++cc;//, clog << l << "~" << l + i << ",";
            }
            if (cc > k)break;
        }
        // clog << cc << endl;
        return cc;
    }
    void sol1(){
        for (int s = 0; s + n <= 15; ++s){
            for (int a = 0; a <= s; ++a){
                int b = s - a;
                for (int sl = 0; sl < 1 << a; ++sl)
                    for (int sr = 0; sr < 1 << b; ++sr){
                        static bool t[210];
                        for (int i = 0; i < a; ++i)t[i] = sl >> i & 1;
                        for (int i = 0; i < n; ++i)t[i + a] = ::s[i];
                        for (int i = 0; i < b; ++i)t[n + a + i] = sr >> i & 1;
                        int c = cal(::s, t, n, n + s);
                        if (c == k){
                            for (int i = 0; i < n + s; ++i)cout << t[i];
                            cout << "\n";
                            return;
                        }
                    }
            }
        }
        cout << "Impossible" << "\n";
    }
}
namespace S2 {
    int s[2010]; // s_i : count < 0^n in 0^i
    int f[2010][2], l[2010][2], sg[2010][2];
    constexpr int inf = 1e9;
    inline bool tmn(int &x, int y){
        return x > y? x = y, 1 : 0;
    }
    void sol2(){
        int cc = 0;
        for (int i = 1; i <= k; ++i){
            s[i] = 0;
            for (int L = 1; L < n && L <= i; ++L)
                s[i] += i - L + 1;
            if (s[i] <= k)cc = i;
            else break;
        }
        for (int i = 0; i <= k; ++i)f[i][0] = f[i][1] = inf;
        f[0][0] = -1;
        for (int i = 1; i <= k; ++i)
            for (int j = 1; j <= cc && s[j] <= i; ++j){
                if (tmn(f[i][j >= n], f[i - s[j]][0] + 1 + j))l[i][j >= n] = j, sg[i][j >= n] = 0;
                if (tmn(f[i][1], f[i - s[j]][1] + 1 + j))l[i][1] = j, sg[i][1] = 1;
            }
        if (f[k][1] >= inf){
            cout << "Impossible" << "\n";
        } else {
            vector<int> T;
            int x = k, y = 1;
            while (x){
                T.emplace_back(l[x][y]);
                tie(x, y) = make_pair(x - s[l[x][y]], sg[x][y]);
            }
            sort(T.begin(), T.end(), greater<>{});
            bool fi = 1;
            for (int x : T){
                if (!fi)cout << '1';
                else fi = 0;
                while (x--)cout << '0';
            }
            cout << "\n";
        }
    }
}
namespace S3 {
    inline int C(int n){
        return n * (n + 1) / 2;
    }
    void sol3(){
        int L = n;
        while (1){
            if (C(L) - C(L - n + 1) > k){
                cout << "Impossible" << "\n";
                return;
            }
            if (C(L) - 1 >= k && C(L) - C(L - n + 1) <= k){
                int mx = L - n + 1, re = C(L) - k;
                basic_string<bool> rs; rs.resize(L + 1);
                for (int i = mx; i; --i){
                    if (re >= i){
                        re -= i;
                        fill_n(rs.begin() + L - i - n + 2, n, 1);
                    }
                }
                assert(!re);
                // {
                //     clog << k << "<>" << S1::cal(::s, const_cast<bool*>(rs.data()) + 1, n, L) << endl;
                // }
                for (int i = 1; i <= L; ++i)cout << rs[i];
                cout << "\n";
                return;
            }
            ++L;
        }
    }
}
void work(){
    cin >> n >> k >> ss;
    for (int i = 0; i < n; ++i)s[i] = ss[i] - '0';
    if (1 <= c && c <= 3)return S1::sol1(); // 1~3   15pts
    if (4 <= c && c <= 6)return S2::sol2(); // 4~6   15pts
    if (7 <= c && c <= 9)return S3::sol3(); // 7~9   15pts
}
int main(){
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    // freopen("string3.in", "r", stdin);
    // freopen(".out", "w", stdout);
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int t;
    cin >> c >> t;
    while (t--)work();
    return 0;
} // g++ string.cpp -o string -std=gnu++14 -O2 -static