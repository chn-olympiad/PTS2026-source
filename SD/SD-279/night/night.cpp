#include <bits/stdc++.h>
using namespace std;
//RP >= Code::blocks >> DEV
typedef long long li;
namespace vvars {
    int t, c, n, m;
    const int maxn=255;
    int a[maxn];
    int b[maxn];
};
using namespace vvars;
int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    cin.tie(0);
    cout.tie(0);
    cin >> c >> t;
    while(t--) {
        cin >> n >> m;
        for(int i=1; i<=n; i++) cin >> a[i];
        for(int i=1; i<=m; i++) cin >> b[i];
        if(n==m) {
            bool fg=1;
            for(int i=1; i<=n; i++) {
                if(a[i]^b[i]) {fg=0; break;}
            }
            if(!fg) cout << "No\n";
            else cout << "Yes\n\n";
            continue;
        }
//        if(c<4) {

//            continue;
//       }
        if(c==3) {
            int ca=0;
            for(int i=1; i<=n; i++) ca^=a[i];
            if(ca^b[1]) {cout << "No\n"; continue;}
            cout << "Yes\n";
            for(int i=1; i<n; i++) cout << "1 ";
            cout << "\n";
            continue;
        }
        if(c>6&&c<12) {
            //7 8 9 10 11: kanzuozhan
            bool fg=1;
            for(int i=1; i<m; i++) {
                if(a[i]^b[i]) {fg=0; break;}
            }
            if(!fg) {cout << "No\n"; continue;}
            int ca=0;
            for(int i=m; i<=n; i++) ca^=a[i];
            if(ca^b[m]) {cout << "No\n"; continue;}
            if((n-m)%3) {cout << "No\n"; continue;}
            cout << "Yes\n";
            int opa=0, opb=n-m+1;
            for(int i=1; i<=n-m; i++) {
                if(opa==2) {
                    cout << "1 ";
                    opa=0;
                    opb++;
                }
                else {
                    cout << "2 ";
                    opa++;
                    opb-=2;
                }
            }
            cout << "\n";
            continue;
        }
        cout << "No\n";
    }
}

