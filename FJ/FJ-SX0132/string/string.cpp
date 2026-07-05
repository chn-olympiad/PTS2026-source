#include <bits/stdc++.h>
#define int long long
using namespace std;
int c,t;
int n,k;
string s;

signed main() {
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    cin >> c >> t;
    while(t--) {
        cin >> n >> k >> s;
        bool oo = 1,ii = 1;
        int p = 0,l = s.length();
        for(int i = 0;i < s.length();i++) {
            p += i;
            if(s[i] == '1') oo = 0;
            if(s[i] == '0') ii = 0;
        }
        if(p > k) {
            cout << "Impossible\n";
            continue;
        }
        string ans = "";
        if(oo) {
            int m = 0;
            while(m < k) {
                int w = 0,q = 0;
                while(true) {
                    w++;
                    int qq = 0;
                    for(int i = 1;i <= min(w,l-1);i++) {
                        qq += w-i+1;
                    }
                    if(qq > k-m) break;
                    q = qq;
                    ans += '0';
                }
                // cout << q << " " << w << " " << l << endl;
                // int qq = 0;
                // for(int i = 1;i <= min(w,l-1);i++) {
                //         qq += w-i+1;
                //         cout << qq <<" "<< w-i+1 << endl;
                //     }
                //     cout << qq << endl;
                m += q;
                ans += '1';
            }
            for(int i = 0;i < ans.length()-1;i++) cout << ans[i];
            cout << "\n";
        }
        if(ii) {

        }
    }
    return 0;
}