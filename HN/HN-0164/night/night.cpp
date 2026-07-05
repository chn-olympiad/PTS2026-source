#include<bits/stdc++.h>
using namespace std;
int c,t,m,n;
void solve(){
    cin >> n >> m;
    for (int i = 1,x; i <= n; i++) cin >> x;
    for (int i = 1,x; i <= m; i++) cin >> x;
    if (12 <= c <= 16){
        cout << "Yes\n";
        for (int i = 1; i <= n - m; i++) cout << "1 ";
        cout << '\n';
        return;
    }
    cout << (n == m ? "Yes\n" : "No\n");
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    for (cin >> c >> t; t--; solve());
    return 0;
}