#include <bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 250 + 10;

int c, t;

int n, k;

string s;

void BF () {
    for (int l = n ; l <= 16 ; l ++) {
        for (int S = 0 ; S < (1 << l) ; S ++) {
            int flg = 0, K = 0;
            for (int L = (l - 1) ; L >= 0 ; L --) {
                for (int R = L, c = 1 ; R >= 0 ; R --, c ++) {
                    if ((s[c] - '0') != ((S >> R) & 1)) break;
                    if (c == n) {flg = 1; break;}
                }
                if (flg) break;
            }

            if (! flg) continue;

            for (int L = (l - 1) ; L >= 0 ; L --) {
                for (int R = L, c = 1 ; R >= 0 ; R --, c ++) {
                    int v = ((S >> R) & 1), x = s[c] - '0';
                    if (v < x) { K += (R + 1); break; }
                    if (v > x) break;
                    if (c == n) break;
                    K ++;
                }

                if (K > k) break;
            }

            if (K == k) {
                for (int i = (l - 1) ; i >= 0 ; i --) 
                    cout << ((S >> i) & 1);
                cout << '\n';
                return;
            }
        }
    }

    cout << "Impossible\n";

}

void solve () {
    cin >> n >> k >> s;

    s = " " + s;

    if (c <= 3) BF ();
    else cout << "Impossible\n";
}

signed main () {
    ios :: sync_with_stdio (false);
    cin.tie (0), cout.tie (0);

    freopen ("string.in", "r", stdin);
    freopen ("string.out", "w", stdout);

    cin >> c >> t;
    while (t --) solve ();
}