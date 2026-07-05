// wowaka is the best musician in the world
#include<cmath>
#include<cstdio>
#include<cstring>
#include<iostream>
#include<algorithm>
#include<vector>
#define mp make_pair
#define fo(i , x , y) for(int i = x ; i <= y ; i++)
#define go(i , x , y) for(int i = x ; i >= y ; i--)
using namespace std;
namespace Solution1{
int n , k , l , r;
string s , cur1 , cur2 , ans , cur;
bool flag;
bool check(string t){
    int cnt = 0;
    fo(l , 0 , t.size() - 1)
        for(int len = 1 ; l + len - 1 <= t.size() - 1 ; len++)
            if(t.substr(l , len) < s)
                cnt++;
    if(cnt == k) return true;
    else return false;
}
void dfs2(int);
void dfs1(int now){
    if(now > l){
        dfs2(1);
        return;
    }
    cur1[now - 1] = '0';
    dfs1(now + 1);
    cur1[now - 1] = '1';
    dfs1(now + 1);
}
void dfs2(int now){
    if(now > r){
        cur = cur1.substr(0 , l) + s + cur2.substr(0 , r);
        if(check(cur)){
            if(flag == false)
                ans = cur , flag = true;
        }
        return;
    }
    cur2[now - 1] = '0';
    dfs2(now + 1);
    cur2[now - 1] = '1';
    dfs2(now + 1);
}
void solve(){
    cin >> n >> k >> s;
    cur1 = cur2 = "0000000000000000000000000";
    for(int len = n ; len <= 15 ; len++){
        for(l = 0 , r = len - n - l ; r >= 0 ; l++ , r--){
            dfs1(1);
            if(flag) break;
        }
        if(flag) break;
    }
    if(flag) cout << ans << "\n";
    else cout << "Impossible\n";
    flag = false;
}
}
namespace Solution2{
int n , k , cc;
string s , ans;
string cal(int de){
    int c = cc - de;
    string ans = s;
    fo(i , 1 , c) ans += "0";
    int kk = k;
    kk -= c * (n - 1);
    while(kk){
        int m = 1;
        fo(i , 2 , 100){
            if(i * (i + 1) / 2 > kk) break;
            m = i;
        }
        ans += "1";
        fo(i , 1 , m) ans += "0";
        kk -= m * (m + 1) / 2;
    }
    return ans;
}
void solve(){
    cin >> n >> k >> s;
    if((n + 1) * n / 2 - 1 > k){
        cout << "Impossible\n";
        return;
    }
    k -= (n + 1) * n / 2 - 1;
    cc = k / (n - 1);
    string ans = cal(0);
    fo(i , 1 , min(cc , 3)){
        string tmp = cal(i);
        if(ans.size() > tmp.size())
            ans = tmp;
    }
    cout << ans << "\n";
}
}
int main(){
    freopen("string.in" , "r" , stdin);
    freopen("string.out" , "w" , stdout);
    ios :: sync_with_stdio(0) , cin.tie(0) , cout.tie(0);
    int c , T = 1;
    cin >> c >> T;
    if(c <= 3)
        while(T--) Solution1 :: solve();
    else
        while(T--) Solution2 :: solve();
}
