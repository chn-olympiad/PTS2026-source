#include<bits/stdc++.h>
using namespace std;
#define _for(i, a, b) for(int i = (a); i <= (b); ++i)
#define _rfo(i, a, b) for(int i = (a); i >= (b); --i)
using LL = long long;
const int INF = 1E9;
int c, A[205];
void solve(){
    int n, k, ml = INF;
    string S, ans;
    cin >> n >> k >> S;
    auto chk = [&](int l, int r, int a, int b, string &s, string &s1){
        //s[l,r] vs s1[a,b] 1:< -1:> 0:=
        for(int j = l, i = a; i <= a && j <= r; ++i, ++j){
            if(s[j] < s1[i]) return 1;
            if(s[j] > s1[i]) return -1;
        }
        if(r - l + 1 == b - a + 1) return 0;
        return (r - l + 1 > b - a + 1) ? -1 : 1;
    };
    int res;
    map<string, int> M;
    function<int(int, string&)> dfs = [&](int t, string &s){
        if(M.count(s)) return 0;
        ++M[s];
        if(res == k){
            if(t < ml) return ans = s, ml = t;
            else return 0;
        }
        if(res > k) return 0;
        if(t > 15) return 0;
        string s1 = '0' + s;
        int ret = 0;
        _for(i, 0, t){
            int pd = chk(0, i, 0, n - 1, s1, S);
            res += (pd == 1), ret -= (pd == 1);
        }
        dfs(t + 1, s1), res += ret, ret = 0, s1 = '1' + s;
        _for(i, 0, t){
            int pd = chk(0, i, 0, n - 1, s1, S);
            res += (pd == 1), ret -= (pd == 1);
        }
        dfs(t + 1, s1), res += ret, ret = 0, s1 = s + '0';
        _for(i, 0, t){
            int pd = chk(i, t, 0, n - 1, s1, S);
            res += (pd == 1), ret -= (pd == 1);
        }
        dfs(t + 1, s1), res += ret, ret = 0, s1 = s + '1';
        _for(i, 0, t){
            int pd = chk(i, t, 0, n - 1, s1, S);
            res += (pd == 1), ret -= (pd == 1);
        }
        return dfs(t + 1, s1), res += ret;
    };
    if(1 <= c && c <= 3){
        res = 0;
        _for(i, 0, n - 1) _for(j, i, n - 1) res += (chk(i, j, 0, n - 1, S, S) == 1);
        dfs(n, S);
        if(ans == "") cout << "Impossible\n";
        else cout << ans << "\n";
    }else if(4 <= c && c <= 6){
        k -= (n - 1) * (n + 2) / 2;
        if(k < 0) return cout << "Impossible\n", void();
        cout << S;
        //_for(i, 1, (k - res) / (n - 1)) cout << "0";
        vector<int> F(k + 1, INF), G(k + 1), C(n + 1);
        F[0] = 0;
        _for(j, n - 1, k){
            int nf = F[j - (n - 1)] + 1;
            if(nf < F[j]) F[j] = nf, G[j] = n;
        }
        _for(i, 1, n - 1) _for(j, A[i], k){
            int nf = F[j - A[i]] + (i + 1);
            if(nf < F[j]) F[j] = nf, G[j] = i;
        }
        int nw = k;
        while(nw) ++C[G[nw]], nw -= (G[nw] == n ? n - 1 : A[G[nw]]);
        _for(i, 1, C[n]) cout << 0;
        _for(i, 1, n - 1) _for(j, 1, C[i]){
            cout << 1;
            _for(i, 1, j) cout << 0;
        }
        cout << "\n";

    }else cout << ('0' + S) << "\n";
}
int main(){
    _for(i, 1, 200) A[i] = i * (i + 1) / 2;
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int T;
    cin >> c >> T;
    while(T--) solve();
    return 0;
}
