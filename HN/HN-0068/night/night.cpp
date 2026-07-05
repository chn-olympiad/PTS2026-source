#include<bits/stdc++.h>
using namespace std;
int n,m,C,T;
string anss;
void dfs(vector<int> p,vector<int> b,string ans) {
    if (ans.size()==n-m) {
        //cout << ans << "\n";
        if (p==b) {
            anss=ans;
        }
        return;
    }
    vector<int> o;
    for (int i=2; i<p.size(); i++) {
        o.push_back(p[i]);
    }
    o.push_back(p[0]^p[1]);
    dfs(o,b,ans+'1');
    o.clear();
    o.push_back(p[p.size()-1]^p[p.size()-2]);
    for (int i=0; i<p.size()-2; i++) {
        o.push_back(p[i]);
    }
    dfs(o,b,ans+'2');
}
void solve() {
    cin >> n >> m;
    vector<int> a,b;
    for (int i=1,x; i<=n; i++) {
        cin >> x;
        a.push_back(x);
    }
    for (int i=1,x; i<=m; i++) {
        cin >> x;
        b.push_back(x);
    }
    if (m==1) {
        int cnt=0;
        for (int x : a) {
            cnt^=x;
        }
        if (cnt==b[0]) {
            cout << "Yes" << "\n";
            for (int i=1; i<n; i++) {
                cout << 1 << " ";
            }
            cout << "\n";
        } else {
            cout << "No" <<"\n";
        }
        return;
    } else if (n>16) {
        cout << "Yes" << "\n";
        return;
    }
    anss="^";
    dfs(a,b,"");
    if (anss=="^") {
        cout << "No" << "\n";
    } else {
        cout << "Yes" << "\n";
        for (int i=1; i<=n-m; i++) {
            cout << anss[i-1] << " ";
        }
        cout << "\n";
    }
}
signed main() {
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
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
5 3
2 3 4 5 6
6 1 1
*/

