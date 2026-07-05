#include<bits/stdc++.h>
using namespace std;

const int N = 210;

int C, T;
int n, m;
string s, t, ans;

namespace sub1{
    bool flag;
    void dfs(int pos, int lim){
        if(pos == lim){
            for(int k = 0; k <= lim; k ++){
                ans = t.substr(0, k) + s + t.substr(k, lim - k);
                int cnt = 0;
                for(int j = 1; j <= (int)ans.length(); j ++){
                    for(int i = 0; i + j <= (int)ans.length(); i ++){
                        if(ans.substr(i, j) < s){
                          cnt ++;
                        }
                    }
                }
                if(cnt == m){
                    flag = 1;
                    break;
                }
            }
            return;
        }
        for(int i = 0; i <= 1; i ++){
            t[pos] = char(i + '0');
            dfs(pos +  1, lim);
            if(flag == 1) return;
        }
    }
    void work(){
        flag = 0;
        ans = "";
        t = "";
        for(int i = 1; i <= 15 - n; i ++){
            t += '0';
            dfs(0, i);
            if(flag == 1) break;
        }
        // cerr << ans << "\n";///
        if(flag == 0){
            cout << "Impossible\n";
        }else{
            cout << ans << "\n";
        }
    }
}

namespace subD{
    bool flag;
    void dfs(int pos, int lim){
        if(pos == lim){
            for(int k = lim; k >= 0; k --){
                ans = t.substr(0, k) + s + t.substr(k, lim - k);
                int cnt = 0;
                for(int j = 1; j <= (int)ans.length(); j ++){
                    for(int i = 0; i + j <= (int)ans.length(); i ++){
                        if(ans.substr(i, j) < s){
                          cnt ++;
                        }
                    }
                }
                if(cnt == m){
                    flag = 1;
                    break;
                }
            }
            return;
        }
        for(int i = 0; i <= 1; i ++){
            t[pos] = char(i + '0');
            dfs(pos +  1, lim);
            if(flag == 1) return;
        }
    }
    void work(){
        flag = 0;
        ans = "";
        t = "";
        for(int i = 1; i <= 20; i ++){
            t += '0';
            dfs(0, i);
            if(flag == 1) break;
        }
        // cerr << ans << "\n";///
        if(flag == 0){
            cout << "Impossible\n";
        }else{
            cout << ans << "\n";
        }
    }
}

void solve(){
    cin >> n >> m;
    cin >> s;
    if(10 <= C && C <= 12){
        subD::work();
    }else{
        sub1::work();
    }
    
}

int main(){

    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);

    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> C >> T;
    while(T--){
        solve();
    }

    return 0;
}