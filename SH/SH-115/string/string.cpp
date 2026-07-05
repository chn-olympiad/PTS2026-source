#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200, K = 3e3;
int n, k, C, T, dp[K + 5], ls[K + 5], as[K + 5];
string s;
bitset<K + 5> km;

inline const string tbs(int x, int l){
    string s;
    for(int i = 0; i < l; ++ i) s += (char)(48 ^ (x >> i & 1));
    return s;
}

inline bool lexls(const string& a, const string& b){
    if(a.length() < b.length()){
        for(int i = 0; i < a.length(); ++ i) if(a[i] != b[i]) return a[i] < b[i];
        return 1;
    }
    else{
        for(int i = 0; i < b.length(); ++ i) if(a[i] != b[i]) return a[i] < b[i];
        return 0;
    }
}

inline bool chk(const string& str){
    int t = 0;
    const int n = str.length();
    for(int l = 0; l < n; ++ l) for(int len = 1; len <= n - l; ++ len) if(lexls(str.substr(l, len), s)) ++ t;
    //cout << str << ' ' << t << '\n';
    return t == k;
}

inline void solveA(){
    for(int len = n; len <= 15; ++ len) for(int l = 0; l <= len - n; ++ l){
        const int r = len - n - l;
        for(int xl = 0; xl < (1 << l); ++ xl) for(int xr = 0; xr < (1 << r); ++ xr) if(chk(tbs(xl, l) + s + tbs(xr, r))){
            cout << tbs(xl, l) + s + tbs(xr, r) << '\n';
            return;
        }
    }
    cout << "Impossible\n";
}

inline ll ns(int x){
    const ll w = min(x, n - 1);
    return (x + 1) * w - (w * (w + 1) >> 1);
}

inline void solveB(){
    memset(dp, 0xff, sizeof(dp));
    km.reset();
    for(int i = 1; (as[i] = ns(i)) <= k; ++ i){
        dp[as[i]] = i;
        ls[as[i]] = i;
        km.set(i);
        if(as[i] == k){
            if(i >= n) for(int j = 0; j < i; ++ j) cout << '0';
            else cout << "Impossible";
            cout << '\n';
            return;
        }
    }
    for(int i = 1; i <= k; ++ i) if(dp[i] != -1){
        for(int j = 1; i + as[j] <= k; ++ j) if(dp[i] + j + 1 < dp[i + as[j]]){
            dp[i + as[j]] = dp[i] + j + 1;
            ls[i + as[j]] = j;
        }
    }
    //for(int i = 1; i <= k; ++ i) cout << dp[i] << ' ';
    //cout << '\n';
    int l = -1;
    for(int i = n; as[i] <= k; ++ i) if(dp[k - as[i]] != -1 && (l == -1 || dp[k - as[i]] < dp[k - as[l]])) l = i;
    if(l == -1){
        cout << "Impossible\n";
        return;
    }
    for(int i = 0; i < l; ++ i) cout << '0';
    cout << '1';
    for(k -= as[l]; !km[k]; k -= as[ls[k]]){
        for(int i = 0; i < ls[k]; ++ i) cout << '0';
        cout << '1';
        //cout << k << '-' << dp[k] << '-' << ls[k] << ' ';
    }
    for(int i = 0; i < ls[k]; ++ i) cout << '0';
    //cout << k << ' ';
    cout << '\n';
    //cout << l << ' ' << dp[k - as[l]] << '\n';
}

int main(){
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cin.tie(0)->sync_with_stdio(0);
    cin >> C >> T;
    while(T --){
        cin >> n >> k >> s;
        if(4 <= C && C <= 6) solveB();
        else solveA();
    }
}
