#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 3e3 + 5;
int C, T, n, k, lim;
bool flag, tmp[N];
string s, ans;

inline void dfs(int x) {
    if(flag) return ;

    if(x == lim + 1) {
        for(int i = 1 ; i <= lim - n + 1 ; ++ i) {
            for(int j = 1 ; j <= n ; ++ j)
                if(s[j] - '0' != tmp[i + j - 1]) goto place1;

            goto place2;

            place1:;
        }

        return ;

        place2:;

        int res = 0;
        
        for(int i = 1 ; i <= lim ; ++ i)
            for(int j = i ; j <= lim ; ++ j) {
                bool ok = false;

                for(int k = 1 ; k <= min(n, j - i + 1) ; ++ k) {
                    if(s[k] - '0' > tmp[i + k - 1]) goto place3;
                    else if(s[k] - '0' < tmp[i + k - 1]) {
                        ok = true;

                        break ;
                    }
                }

                if(ok || j - i + 1 >= n) -- res;
                place3:;
                ++ res;
            }

        if(res == k) {
            flag = true;
            
            for(int i = 1 ; i <= lim ; ++ i)
                cout << tmp[i];
            cout << '\n';
        }

        return ;
    }

    tmp[x] = false;
    dfs(x + 1);

    tmp[x] = true;
    dfs(x + 1);

    return ;
}

signed main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);

    ios_base :: sync_with_stdio(NULL);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> C >> T;

    while(T --) {
        flag = false;

        cin >> n >> k >> s;

        if(C == 1 || C == 2 || C == 3) {
            s = " " + s;

            for(int i = n ; i <= 15 ; ++ i) {
                lim = i;
                dfs(1);

                if(flag) break ;
            }

            if(! flag) cout << "Impossible\n";

            continue ;
        }

        if(C == 4 || C == 5 || C == 6) {
            ans = s;

            if(k < n * (n + 1) / 2 - 1) {
                cout << "Impossible\n";
                continue ;
            }
            else if(k == n * (n + 1) / 2 - 1) {
                for(auto i : s) cout << i;
                cout << '\n';

                continue ;
            }

            k -= n * (n + 1) / 2 - 1;

            while(k >= 2 * (n - 1)) {
                k -= n - 1;
                ans += '0';
            }

            int K = k;
            string t = ans;

            while(k) {
                ans += '1';

                int val;

                for(val = 1 ; val * (val + 1) / 2 <= k ; ++ val) ; 

                -- val;

                for(int i = 1 ; i <= val ; ++ i)
                    ans += '0';
                
                k -= val * (val + 1) / 2;
            }

            k = K;

            while(k >= n - 1) {
                k -= n - 1;
                t += '0';
            }

            while(k) {
                t += '1';

                int val;

                for(val = 1 ; val * (val + 1) / 2 <= k ; ++ val) ; 

                -- val;

                for(int i = 1 ; i <= val ; ++ i)
                    t += '0';
                
                k -= val * (val + 1) / 2;
            }

            if(ans.size() > t.size()) ans = t;

            for(auto i : ans) cout << i;
            cout << '\n';

            continue ;
        }
    }

    return 0;
}