#include <bits/stdc++.h>
using namespace std;
//RP >= Code::blocks >> DEV
typedef long long li;
namespace vvars {
    int t, n, c, k;
    const int maxn=205;
    string s;
};
using namespace vvars;
//name space fr {
//   ;
//};
//using name space fr;
int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cin.tie(0);
    cout.tie(0);
    int c;
    cin >> c >> t;
    while(t--) {
        cin >> n >> k;
        cin >> s;
        if(c<4) {
        	cout << "Impossible\n";
            continue;
        }
        if(c<7) {
            int k2=((n*(n+1))>>1)-1;
            if(k2>k) cout << "Impossible\n";
            else if(k2==k) cout << s << "\n";
            else {
                int n2=n-1;
                while(1) {
                    while(k2+min(n+1, n2)<=k) {
                        n++;
                        s.push_back('0');
                        k2+=min(n, n2);
                    }
                    if(k2==k) {cout << s << "\n"; break;}
                    s.push_back('1'), n=0;
                }
            }
            continue;
        }
        cout << "Impossible\n";
    }
}

