#include<bits/stdc++.h>
using namespace std;
const int N = 5e3+5;
#define ll long long
int TEST;
namespace wave{
    int n, k, m;
    string s, tmp, ans;
    bool check(string t){
        int sum = 0;
        for (int i = 0;i < t.size();i++){
            int j = 0;
            while (i + j < t.size() && j < s.size() && s[j] == t[i + j]) ++j;
            sum += j;
            if (j == s.size()){
                --sum;
                continue;
            }
            if (i + j == t.size()){
                continue;
            }
            if (s[j] < t[i + j]) continue;
            sum += t.size() - i - j;
        }
        return sum == k;
    }
    void dfs(int u){
        if (u > m){
            for (int i = 0;i <= m;i++){
                string l = tmp.substr(0, i);
                string r = "";
                if (i < m) r = tmp.substr(i);
                if (check(l + s + r)){
                    ans = l + s + r;
                    break;
                }
            }
            return;
        }
        tmp += "0";
        dfs(u + 1);
        tmp.pop_back();
        tmp += "1";
        dfs(u + 1);
        tmp.pop_back();
    }
    void dash(){
        cin >> n >> k >> s;
        ans = "Impossible";
        if (check(s)){
            cout << s << '\n';
            return;
        }
        for (int len = n + 1;len <= 15;len++){
            m = len - n;
            dfs(1);
            if (ans != "Impossible") break;
        }
        cout << ans << '\n';
    }
}
namespace hyper{
    int len[2005], dp[2005], pre[2005];
    void print(int x){
        if (x == 0) return;
        cout << 1;
        for (int i = 1;i <= pre[x];i++) cout << 0;
        print(x - len[pre[x]]);
    }
    void dash(){
        int n, k;
        string s;
        cin >> n >> k >> s;
        if (n == 1){
            cout << "Impossible\n";
            return;
        }
        for (int i = 1;i <= 2000;i++){
            len[i] = 0;
            for (int j = 1;j <= min(n - 1, i);j++){
                len[i] += i - j + 1;
            }
        }
        if (len[n] > k){
            cout << "Impossible\n";
            return;
        }
        for (int i = 1;i <= k;i++){
            dp[i] = 1e9;
            for (int j = 1;j <= 2000;j++){
                if (len[j] > i) break;
                int t = dp[i - len[j]] + j + 1;
                if (dp[i] > t){
                    dp[i] = t;
                    pre[i] = j;
                }
            }
        }
        int mn = 1e9, id = -1;
        for (int i = n;i <= 2e3;i++){
            if (k - len[i] < 0) break;
            int t = i + dp[k - len[i]];
            if (t < mn){
                mn = t;
                id = i;
            }
        }
        if (id == -1){
            cout << "Impossible\n";
            return;
        }
        for (int i = 1;i <= id;i++) cout << 0;
        print(k - len[id]);
        cout << '\n';
    }
}
signed main(){
    cin.tie(0)->sync_with_stdio(false);
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int T = 1;
    cin >> TEST >> T;
    while (T--){
        if (1 <= TEST && TEST <= 3) wave::dash();
        if (4 <= TEST && TEST <= 6) hyper::dash();
    }
    return 0;
}
/*
1 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100



      ↘
  →→→↗ ↘
--------↘
         ↘        →→→→→→→→↘
          ↘      ↗         ↘
           ↘→→→→↗           ↘
         ----------         ------------

ultra!!!!!!

I dont like deomdash map
/fn
its so hard
rong cuo fei chang di
P2P Conlab 1B dashless is good map
its beautiful and good play
(?)
*/