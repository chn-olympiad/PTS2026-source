#include <bits/stdc++.h>
#define N 205
using namespace std;
string s, ans;
int n, k;
void dfs(int x, string res) {
    if(x > 16) return;
    bool Eq = 0;
    int cnt = 0;
    for(int l = 0; l < x; l++) for(int r = l; r < x; r++) {
        string tmp = "";
        for(int i = l; i <= r; i++) tmp += res[i];
        if(tmp < s) cnt++;
        if(tmp == s) Eq = 1;
    }
    if(cnt == k && Eq) {
        if(x < (int)(ans.length())) ans = res;
        return;
    }
    if(cnt > k) return;
    dfs(x+1, res+"0");
    dfs(x+1, res+"1");
    return;
}
void work1() {
    cin >> n >> k >> s;
    ans = "11111111111111111111111111111";
    dfs(0, "");
    if(ans == "11111111111111111111111111111") cout << "Impossible\n";
    else cout << ans << '\n';
    return;
}
signed main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int C, T;
    cin >> C >> T;
    if(C <= 3) while(T--) work1();
    return 0;
}
//string