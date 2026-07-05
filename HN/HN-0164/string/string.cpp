#include<bits/stdc++.h>
using namespace std;
int c,t,n,k,ans;
string s,now;
bool check(){
    if (now.size() < s.size()) return 0;
    int cnt = 0;
    for (int i = 0; i < now.size(); i++) for (int j = i; j < now.size(); j++) cnt += now.substr(i,j - i + 1) < s;
    if (cnt != k) return 0;
    for (int i = 0; i < now.size(); i++) if (i + s.size() <= now.size() && now.substr(i,s.size()) == s) return 1;
}
void dfs(int x){
    if (x > 15 || x > ans) return;
    if (check()){
        ans = x;
        return;
    }
    now += "1";
    dfs(x + 1);
    now[x] = '0';
    dfs(x + 1);
    now.erase(x);
}
void solve(){
    cin >> n >> k >> s;
    ans = 1e9;
    dfs(0);
    cout << ans << '\n';
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    for (cin >> c >> t; t--; solve());
    return 0;
}