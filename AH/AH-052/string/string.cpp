//exam: string
#include <algorithm>
#include <iostream>
#include <cstdio>
#define int long long
#define OI "string"
using namespace std;
const int MAXN = 205;
string dfs(string, string, int);
int fac[MAXN];
signed main() {

    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    #ifdef OI
    freopen(OI ".in", "r", stdin);
    freopen(OI ".out", "w", stdout);
    #endif // OI

    int c, t;
    cin >> c >> t;
    if(c >= 4 && c <= 6) {
        for(int i = 1; i <= 200; i++) {
            fac[i] = i * (i + 1) / 2;
        }

        while(t--) {

            string s;
            int n, k;
            cin >> n >> k >> s; // all zero

            if(k < fac[n] - 1 || n == 1) { // no way!
                cout << "Impossible" << endl;
            } else {

                cout << s;
                k -= fac[n] - 1;

                while(k >= n) {
                    cout << '0';
                    k -= n - 1;
                }

                while(k) {

                    int m  = upper_bound(fac + 1, fac + 201, k) - fac - 1;
                    k -= fac[m];

                    cout << '1';
                    while(m--) {
                        cout << '0';
                    }
                }

                cout << endl;
            }
        }
    } else {
        while(t--) {

            string s;
            int n, k;
            cin >> n >> k >> s;

            int cnt = 0;
            for(int i = 0; i < n; i++) {

                string e = "";
                for(int j = i; j < n; j++) {

                    e = e + s[j];
                    if(e < s) {
                        cnt++;
                    } else { // no more profit!
                        break;
                    }
                }
            }

            cout << dfs(s, s, k - cnt) << endl;
        }
    }
    return 0;
}
const string NoAns = "Impossible";
string dfs(string cur, string s, int k) {

    int n = cur.size();
    if(k == 0) {
        return cur;
    } else if(n > 15 || k < 0) { // against rule A
        return NoAns;
    }
    //cout << cur << " " << s << " " << k << endl;

    string tmp, res[4];
    int dk;

    //Add0
    tmp = "0";
    dk = k - (tmp < s);

    for(int i = 0 ;i < n; i++) {

        tmp += cur[i];

        if(tmp < s) {
            dk--;
        } else {
            break;
        } if(dk < 0) {
            break;
        }
    }

    res[0] = dfs('0' + cur, s, dk);

    //Add1
    tmp = "1";
    dk = k - (tmp < s);

    for(int i = 0 ;i < n; i++) {

        tmp += cur[i];

        if(tmp < s) {
            dk--;
        } else {
            break;
        } if(dk < 0) {
            break;
        }
    }

    res[1] = dfs('1' + cur, s, dk);

    //Add2
    tmp = "0";
    dk = k - (tmp < s);

    for(int i = n - 1 ;i >= 0; i--) {

        tmp = cur[i] + tmp;

        if(tmp < s) {
            dk--;
        } if(dk < 0) {
            break;
        }
    }

    res[2] = dfs(cur + '0', s, dk);

    //Add3
    tmp = "1";
    dk = k - (tmp < s);

    for(int i = n - 1 ;i >= 0; i--) {

        tmp = cur[i] + tmp;

        if(tmp < s) {
            dk--;
        } if(dk < 0) {
            break;
        }
    }

    res[3] = dfs(cur + '1', s, dk);

    //ReturnRes
    string ans = NoAns;

    for(int i = 0; i <= 3; i++) {
        if(res[i] != NoAns && (ans == NoAns || ans != NoAns && res[i].size() < ans.size())) {
            ans = res[i];
        }
    }

    return ans;
}
