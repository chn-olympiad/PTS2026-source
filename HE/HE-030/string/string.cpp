#include <iostream>
#include <algorithm>
#include <cstring>
#include <vector>
using namespace std;
#define pb push_back
int c, t, n, k;
namespace Sub1{
    string s, ans;
    int cc1 = 0, cc2 = 0;
    int fl = 0;
    void check(string t){
        cc1++;
        vector<string> vec;
        for(int i = 0; i < t.size(); ++i){
            for(int j = 1; i + j - 1 < t.size(); ++j){
                vec.pb(t.substr(i, j));
            }
        }
        // cout << vec.size() << '\n';
        int cnt = 0;
        int ffl = 0;
        for(auto p : vec){
            // cout << p << '\n';
            cnt += (p < s);
            // if(p < s) cout << p << '\n';
            if(p == s) ffl = 1;
        }  
        cc2 += (cnt > k);
        // cout << cnt << '\n';
        if(cnt == k && ffl) ans = t, fl = 1; 
    }
    void dfs(int cnt, int lim, string t){
        if(cnt == lim){
            check(t);
            return;
        }
        string cp = t;
        dfs(cnt + 1, lim, t + '1');
        if(fl) return;
        dfs(cnt + 1, lim, t + '0');
    }
    void Main(){
        fl = 0;
        cin >> n >> k;
        cin >> s;
        for(int i = n; i <= 15; ++i){
            string t = "";
            dfs(0, i, t);
            if(fl) break;
            if(cc1 == cc2) break;
            cc1 = cc2 = 0;
        }
        if(fl) cout << ans << '\n';
        else cout << "Impossible" << '\n';
    }
}

inline void solve(){
    Sub1 :: Main();
    // if(c >= 4 && c <= 6){
    //     Sub2 :: Main();
    // }
    // string t = "00000"; 
    // // cin >> t;
    // Sub1 :: s = "00000";
    // Sub1 :: check(t);
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    cin >> c >> t;
    while(t--) solve();
    return 0;
}