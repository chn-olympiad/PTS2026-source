#include<bits/stdc++.h>
// #define int long long
#define gc getchar
#define pc putchar
#define y1 zhang_kevin
#define fo(i, l, r) for(int i = (l); i <= (r); i++)
#define fd(i, l, r) for(int i = (l); i >= (r); i--)
#define fu(i, l, r) for(int i = (l); i <  (r); i++)
#define vec vector
#define pb push_back
#define eb emplace_back
#define pii pair<int, int>
#define fi first
#define se second
#define puts wrs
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
inline string gs(){
    char ch = gc(); string s = "";
    while(ch < '0' || ch > '1') ch = gc();
    while(ch >= '0' && ch <= '1') s += ch, ch = gc();
    return s;
}
inline void wrs(string s){for(auto ch : s) pc(ch); pc('\n');}
namespace Solution{
    int n, k; string s;
    namespace Brute{
        int a[20];
        inline bool judge(int l, int r){
            int len = min(r - l + 1, (int)s.length());
            fu(i, 0, len){
                if(a[i + l] < s[i] - '0'){
                    return true;
                }
                if(s[i] - '0' < a[i + l]){
                    return false;
                }
            }
            return r - l + 1 < (int)s.length();
        }
        inline bool check(int len){
            bool f = false;
            fo(l, 1, len){
                int r = l + s.length() - 1;
                if(r > len) break;
                bool flag = true;
                fo(i, l, r){
                    if(a[i] != s[i - l] - '0'){
                        flag = false;
                        break;
                    }
                }
                f |= flag;
                if(f) break;
            }
            if(!f) return false;
            // if(len == 6 && a[1] == 0 && a[2] == 1 && a[3] == 1 && a[4] == 1 && a[5] == 0 && a[6] == 0){
            //     cerr << "here" << ' ' << s << '\n';
            // }
            int cnt = 0;
            fo(l, 1, len){
                fo(r, l, len){
                    if(judge(l, r)){
                        cnt++;
                        // cout << l << ' ' << r << '\n';
                        if(cnt > k) break;
                    }
                }
            }
            // if(len == 6 && a[1] == 0 && a[2] == 1 && a[3] == 1 && a[4] == 1 && a[5] == 0 && a[6] == 0){
            //     cerr << judge(2, 4) << '\n';
            //     cerr << a[1] << ' ' << s << '\n';
            // }
            return cnt == k;
        }
        bool hasans = false;
        inline void dfs(int x, int len){
            if(x > len){
                // if(len == 6){
                //     cerr << s << '\n';
                // }
                if(check(len)){
                    hasans = true;
                }
                return;
            }
            if(hasans) return;
            a[x] = 0, dfs(x + 1, len);
            if(hasans) return;
            a[x] = 1, dfs(x + 1, len);
            return;
        }
        inline void Solve(){
            // cout << s << '\n'; return;
            fo(i, 1, 15){
                // cerr << s << '\n';
                hasans = false, dfs(1, i);
                if(hasans){
                    fo(j, 1, i) wr(a[j]);
                    pc('\n');
                    return;
                }
            }
            puts("Impossible");
            return;
        }
    }
    namespace B{
        int a[10005], dp[10005][2005], from[10005][2005];
        vector<pii> t;
        inline bool judge(int l, int r){
            int len = min(r - l + 1, (int)s.length());
            fu(i, 0, len){
                if(a[i + l] < s[i] - '0'){
                    return true;
                }
                if(s[i] - '0' < a[i + l]){
                    return false;
                }
            }
            return r - l + 1 < (int)s.length();
        }
        inline bool check(string t){
            int len = t.length();
            fo(i, 1, len) a[i] = t[i - 1] - '0';
            bool f = false;
            fo(l, 1, len){
                int r = l + s.length() - 1;
                if(r > len) break;
                bool flag = true;
                fo(i, l, r){
                    if(a[i] != s[i - l] - '0'){
                        flag = false;
                        break;
                    }
                }
                f |= flag;
                if(f) break;
            }
            if(!f) return false;
            // if(len == 6 && a[1] == 0 && a[2] == 1 && a[3] == 1 && a[4] == 1 && a[5] == 0 && a[6] == 0){
            //     cerr << "here" << ' ' << s << '\n';
            // }
            int cnt = 0;
            fo(l, 1, len){
                fo(r, l, len){
                    if(judge(l, r)){
                        cnt++;
                        // cout << l << ' ' << r << '\n';
                        if(cnt > k) break;
                    }
                }
            }
            // cerr << len << ' ' << cnt << '\n';
            // if(len == 6 && a[1] == 0 && a[2] == 1 && a[3] == 1 && a[4] == 1 && a[5] == 0 && a[6] == 0){
            //     cerr << judge(2, 4) << '\n';
            //     cerr << a[1] << ' ' << s << '\n';
            // }
            return cnt == k;
        }
        inline void Solve(){
            if(n == 1){
                if(k >= 1){
                    puts("Impossible");
                }else{
                    puts("0");
                }
                return;
            }
            t.clear(); int num = 0;
            memset(dp, 0x3f, sizeof(dp));
            fo(s, 1, k){
                int c = (s - n) * (n - 1) + (n + 2) * (n - 1) / 2, w = s + 1;
                if(s < n) c = s * (s + 1) / 2;
                if(c > 0) t.pb({c, w}), num++;
                // if(s >= n) dp[num][c] = min(dp[num][c], w);
            }
            reverse(t.begin(), t.end());
            fu(i, 0, num){
                if(t[i].se - 1 >= n){
                    dp[i + 1][t[i].fi] = min(dp[i + 1][t[i].fi], t[i].se);
                    // if(t[i].fi == 2000){
                    //     cerr << i << '\n';
                    // }
                }
            }
            // cerr << num << '\n';
            // cerr << dp[1599][2000] << '\n' << '\n';
            fo(i, 1, num){
                fo(j, 0, k){
                    for(int K = 0; t[i - 1].fi * K <= j; K++){
                        if(dp[i - 1][j - t[i - 1].fi * K] + t[i - 1].se * K < dp[i][j]){
                            dp[i][j] = dp[i - 1][j - t[i - 1].fi * K] + t[i - 1].se * K;
                            from[i][j] = K;
                        }
                    }
                }
            }
            if(dp[num][k] == 1061109567) puts("Impossible");
            else{
                int i = num, j = k, sum = 0, cnt = 0;
                vec<int> v;
                while(i >= 1){
                    if(from[i][j] > 0){
                        // cerr << t[i - 1].se - 1 << ' ';
                        v.pb(t[i - 1].se - 1);
                        sum += t[i - 1].se - 1, cnt++;
                    }
                    j -= t[i - 1].fi * from[i][j], i--;
                }
                // cerr << dp[num][k] - sum - cnt << '\n';
                v.pb(dp[num][k] - sum - cnt - 1);
                reverse(v.begin(), v.end());
                string ans = "";
                for(auto p : v){
                    fo(i, 1, p) ans += '0';
                    ans += '1';
                }
                ans.pop_back();
                if(check(ans)) puts(ans);
                else puts("Impossible");
            }
            return;
        }
    }
    inline void solve(int c){
        n = rd(), k = rd(), s = gs();
        if(c <= 3){
            Brute::Solve();
            return;
        }
        if(c >= 4 && c <= 6){
            B::Solve();
            return;
        }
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
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    Solution::Solve();
    // cerr << (double)(clock() - START) / CLOCKS_PER_SEC << " s" << '\n';
    // cerr << 1.0 * abs(&ED - &ST) / 1024 / 1024 << " MB" << '\n';
    return 0;
}//g++ string.cpp -o string -O2 -std=gnu++14 -static -Wall -Wextra