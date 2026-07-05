#include<bits/stdc++.h>
using namespace std;
// #define int long long
// #define DEBUG
#define rep(i, a, b) for(int i = (a) ; i <= (b) ; i++)
int n, k;
int id;
string s;
string ans = "";
int calc(string s, string t){
    int res = 0;
    int l = 0;
    rep(i, 0, t.size() - 1){
        l = 0;
        rep(j, i, t.size() - 1){
            if(s[l] == t[j]){
                l++;
                if(l == s.size())
                    break;
                res++;
            }
            else if(s[l] < t[j])
                break;
            else{
                res += t.size() - j;
                break;
            }
        }
    }
    return res;
}
string tmp;
int dfs(int pos, int len){
    if(pos == len){
        if(tmp.find(s) != -1 && calc(s, tmp) == k){
            ans = tmp;
            return 1;
        }
        return 0;
    }
    tmp.push_back('0');
    if(dfs(pos + 1, len)) return 1;
    tmp.pop_back();
    tmp.push_back('1');
    if(dfs(pos + 1, len)) return 1;
    tmp.pop_back();
    return 0;
}
void solve1(){
    cin >> n >> k;
    cin >> s;
    ans = "";
    rep(i, 1, 15){
        tmp = "";
        if(dfs(0, i)){
            cout << ans << endl;
            return;
        }
    }
    cout << "Impossible" << endl;
}
bool dp[2010][2010];
pair<int, int> pre[2010][2010];
int work(int x){
    if(x < n)
        return x * (x + 1) / 2;
    else
        return n * (n - 1) / 2 + (n - 1) * (x - n + 1);
}
void solve2(){
    cin >> n >> k;
    cin >> s;
    if(s == "0" || work(n) > k){
        cout << "Impossible" << endl;
        return;
    }
    int i = 0;
    while(1){
        i++;
        rep(j, 0, k)
            dp[i][j] = 0;
        if(work(i) <= k)
            dp[i][work(i)] = 1, pre[i][work(i)] = {0, 0};
        for(int j = i ; j > 1 ; j--){
            if(work(i - j) > k) break;
            int xxx = work(i - j);
            for(int l = 0 ; l <= k - xxx ; l++){
                if(dp[j - 1][l]){
                    dp[i][l + xxx] = 1;
                    pre[i][l + xxx] = {j - 1, l};
                }
            }
        }
        if(dp[i][k]){
            string ans = "";
            int cur, cnt;
            cur = i, cnt = k;
            while(1){
                pair<int, int> p = pre[cur][cnt];
                if(p.first){
                    rep(j, 1, cur - p.first - 1)
                        ans += '0';
                    ans += '1';
                    cur = p.first;
                    cnt = p.second;
                }
                else{
                    rep(j, 1, cur)
                        ans += '0';
                    break;
                }
            }
            reverse(ans.begin(), ans.end());
            cout << ans << endl;
            return;
        }
    }
    return;
}
signed main(){
    #ifndef DEBUG
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    #endif 
    ios::sync_with_stdio(false);
    int t;
    cin >> id >> t;
    if(id <= 3)
        while(t--)
            solve1();
    else 
        while(t--)
            solve2();
    return 0;
}