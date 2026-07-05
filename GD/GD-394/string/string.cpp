#include<bits/stdc++.h>
using namespace std;

string s;
int n, k;

string ans = "Impossible";
int sz = 1e9;
void solve1(string t){
    if(t.size() > 15) return;
    int res = 0;
    for(int i = 0; i < t.size(); i ++){
        for(int j = 1; j + i - 1 < t.size(); j ++){
            if(t.substr(i, j) < s) res ++;
        }
    }
    if(t.find(s) != -1 && res == k){
        if(t.size() < sz) sz = t.size(), ans = t;
        return;
    }
    solve1(t + "0");
    solve1(t + "1");
}

bool dp[3000][3000];
int las[5000][3000];
void solve2(){
    memset(dp, 0, sizeof(dp));
    memset(las, 0, sizeof(las));
    char ans[3000];
    int res = 0;
    for(int i = 1; i <= n; i ++){
        res += min(i, n - 1);
    }
    if(res > k){
        cout <<"Impossible\n";
        return;
    }
    cout <<s;
    dp[n][res] = dp[n - 1][res] = 1;
    for(int i = n; i <= k; i ++){
        for(int p = res; p <= k; p ++){
            for(int j = i - 1, cnt = 1; j > n && p - cnt >= res; j --, cnt += min(n - 1, i - j)){
                if(dp[j - 1][p - cnt]){
                    dp[i][p] = 1;
                    las[i][p] = j;
                    break;
                }
            }
            if(res + (i - n) * (n - 1) == p) dp[i][p] = 1;
        }
        if(dp[i][k] == 1){
            int pos = i;
            int oo = k;
            while(pos > n){
                int pp = 1;
                for(int j = pos; j > n && j > las[pos][oo]; j --, pp += min(n - 1, pos - j + 1)) ans[j] = '0';
                ans[las[pos][oo]] = '1';
                pos = las[pos][oo] - 1;
                oo -= pp;
                pp = 1;
            }
            for(int o = n + 1; o <= i; o ++){
                cout <<ans[o];
            }
            cout <<"\n";
            return;
        }
    }
}

int main(){
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);

    int c, t;
    cin >>c>>t;
    while(t --){
        ans = "Impossible";
        sz = 1e9;
        cin >>n>>k;
        cin >>s;
        if(c <= 3){
            solve1("");
            cout <<ans<<"\n";
        }
        else if(c <= 6) solve2();
    }

    return 0;
}