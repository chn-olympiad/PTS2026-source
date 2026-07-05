#include <bits/stdc++.h>
#define int long long
using namespace std;
const int Max = 600;
int c,t;
int n,m,a[Max],b[Max];
int g[Max];
bool bfs(int d,int l,int r) {
    if(d > n-m) {
        bool ok = 1;
        for(int i = 1;i <= m;i++) {
            if(b[i] != a[l+i-1]) ok = false;
        }
        if(ok) {
            cout << "Yes\n";
            for(int i = 1;i < d;i++) cout << g[i] << " ";
            cout << "\n";
            return 1;
        }
    }
    int l1 = a[l],l2 = a[l+1];
    a[r+1] = a[l] ^ a[l+1];
    g[d] = 1;
    bfs(d+1,l+2,r+1);
    a[l] = l1,a[l+1] = l2;
    int r1 = a[r],r2 = a[r-1];
    a[l-1] = a[r] ^ a[r-1];
    g[d] = 2;
    bfs(d+1,l-1,r-2);
    return 0;
}
signed main() {
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    cin >> c >> t;
    while(t--) {
        cin >> n >> m;
        for(int i = 300;i <= 300+n-1;i++) cin >> a[i];
        for(int i = 1;i <= m;i++) cin >> b[i];
        if(m == 1) {
            for(int i = 300+1;i <= 300+n-1;i++) {
                a[i] = a[i-1] ^ a[i];
                // cout << a[i] << endl;
            }
            // cout << a[n] << " " << b[1] << endl;
            if(a[300+n-1] == b[1]) {
                cout << "Yes\n";
                for(int i = 1;i < n;i++) cout << 1 << " ";
                cout << "\n";
            }
            else cout << "No\n";
            continue;
        }
        if(!bfs(1,300,300+n-1)) cout << "No\n";
    }
    return 0;
}
