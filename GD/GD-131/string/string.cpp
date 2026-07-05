#include <bits/stdc++.h>
#define int long long
#define pii pair <int, int>
#define pb emplace_back
#define chkmx(a, b) (a = max(a, (b)))
#define chkmn(a, b) (a = min(a, (b)))
using namespace std;
const int N = 200 + 5, K = 3005;
int n, k, dp[K], pre[K];
string S;
void solve1(){
    int cnt = n * (n + 1) / 2 - 1;
    if (cnt > k){
        cout << "Impossible\n";
        return;
    }
    k -= cnt;
    cout << S;
    int con = n;
    // while (k){
    //     int add = min(n - 1, con + 1);
    //     if (add <= k){
    //         cout << 0;
    //         k -= add;
    //         con ++;
    //     }else{
    //         cout << 1;
    //         con = 0;
    //     }
    // }
    // cout << '\n';
    vector <pii> thing;
    for (int i = 1; i <= n; i ++) thing.pb(i, i * (i - 1) / 2);
    thing[0].second = n - 1;
    memset(dp, 0x3f, sizeof(int) * (k + 1));
    dp[0] = 0;
    for (int i = 0; i < n; i ++){
        int p = thing[i].first, v = thing[i].second;
        for (int j = v; j <= k; j ++){
            if (dp[j] > dp[j - v] + p) pre[j] = p;
            chkmn(dp[j], dp[j - v] + p);
        }
    }
    vector <int> ar;
    while (k){
        int p = pre[k], v = thing[p - 1].second;
        k -= v;
        ar.pb(p);
    }
    sort(ar.begin(), ar.end());
    for (auto it : ar){
        if (it == 1){
            cout << 0;
        }else{
            cout << 1;
            for (int i = 0; i < it - 1; i ++) cout << 0;
        }
    }
    cout << '\n';
}
signed main(){
    cin.tie(0)->sync_with_stdio(0);
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int c, _;
    cin >> c >> _;
    while (_ --){
        cin >> n >> k >> S;
        if (c >= 4 && c <= 6){
            solve1();
            continue;
        }
        if (n <= 15){
            int flag = 0;
            string ans;
            for (int len = n; len <= 15; len ++){
                for (int s = 0; s < (1 << len); s ++){
                    string nw;
                    for (int i = 0; i < len; i ++) nw.push_back('0' + (bool)(s & (1 << i)));
                    int cnt = 0, eq = 0;
                    for (int l = 0; l < len; l ++){
                        int cmp = 0;
                        for (int r = l; r < len; r ++){
                            if (cmp == 0 && r - l + 1 > n) cmp = 1;
                            if (cmp == 0 && r - l + 1 <= n){
                                if (nw[r] > S[r - l]) cmp = 1;
                                if (nw[r] < S[r - l]) cmp = -1;
                            }
                            if (cmp == 0 && r - l + 1 == n) eq = 1;
                            if (cmp < 0 || cmp == 0 && r - l + 1 < n) cnt ++;
                        }
                    }
                    if (eq && cnt == k){
                        flag = 1;
                        ans = nw;
                        break;
                    }
                }
                if (flag) break;
            }
            if (flag) cout << ans << '\n';
            else cout << "Impossible\n";
            continue;
        }
    }
    return 0;
}