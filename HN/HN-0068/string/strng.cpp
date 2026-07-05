#include<bits/stdc++.h>
using namespace std;
int C,T=1;
int n,k;
string s,ans;
void dfs(string p) {
    if (p.size()>15) {
        return;
    }
    int f=0,o=0;
    for (int i=0; i<p.size(); i++) {
        string g;
        for (int j=i; j<p.size(); j++) {
            g+=p[j];
            if (g==s) {
                f=1;
            }
            //if (p=="0101") cout << g << " " << s << " " << (g<s) <<"\n";
            o+=g<s;
        }

    }
    if (o==k && f) {
        if (ans=="Impossible" || p.size()<ans.size()) {
            ans=p;
        }
        return;
    }
    dfs(p+'1');
    dfs(p+'0');
}
void solve() {
    cin >> n >> k >> s;
    ans="Impossible";
    dfs("");
    cout << ans << "\n";
}
signed main() {
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
     ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> C >> T;
    while (T--) {
        solve();
    }
    return 0;
}
/*
0 1
3 9
101
*/

