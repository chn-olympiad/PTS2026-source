#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 205;
int c, t, n, K, a[N], b[N];
string s;
void solve(){
    cin >> n >> K >> s;
    s = ' ' + s;
    for (int i = 1; i <= n; ++ i){
        b[i] = s[i] - '0';
    }
    if (c <= 3 && c >= 1){
        bool f = 0;
        for (int i = n + 1; i <= 15; ++ i){
            for (int j = 0; j < (1 << i); ++ j){
                for (int k = 1; k <= i; ++ k){
                    a[k] = (j >> (i - k)) & 1;
                }
                bool WXH = 0;
                int CXM = 0;
                for (int k = 1; k <= i; ++ k){
                    bool vis = 0;
                    for (int l = k; l <= i; ++ l){
                        if (! vis){
                            if (l - k + 1 > n){
                                ++ CXM;
                                if (CXM > K) break;
                            }
                            else if (a[l] > b[l - k + 1]){
                                vis = 1;
                                break;
                            } else if (a[l] < b[l - k + 1]){
                                ++ CXM;
                                vis = 1;
                                if (CXM > K){
                                    break;
                                }
                            } else{
                                if (l - k + 1 == n){
                                    WXH = 1;
                                    break;
                                }else{
                                    ++ CXM;
                                    if (CXM > K) break;
                                }
                            }
                        } else{
                            ++ CXM;
                            if (CXM > K) break;
                        }
                    }
                    if (CXM > K) break;
                }
                if (CXM == K && WXH){
                    for (int k = 1; k <= i; ++ k){
                        cout << a[k];
                    }
                    cout << '\n';
                    f = 1;
                    break;
                }
            }
            if (f){
                break;
            }
        }
        if (! f){
            cout << "Impossible\n";
        }
        return ;
    }
    if (c <= 6){
        int sbd = n * (n + 1) / 2 - 1, cxm = n;
        if (sbd > K){
            cout << "Impossible\n";
            return ;
        }
        for (int i = 1; i <= n; ++ i) a[i] = b[i];
        int last = n + 1;
        while (K > sbd){
            if (sbd + min(last, cxm - 1) <= K){
                ++ n;
                a[n] = 0;
                sbd += min(last, cxm - 1);
                ++ last;
            } else{
                ++ n;
                a[n] = 1;
                ++ n;
                a[n] = 0;
                ++ sbd, last = 2;
            }
        }
        for (int i = 1; i <= n; ++ i) cout << a[i];
        cout << '\n';
        return ;
    }
    return ;
}
signed main (){
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    cin >> c >> t;
    while (t --) solve();
    return 0;
}
