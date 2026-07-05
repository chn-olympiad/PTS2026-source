#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll C, T, n, l, k;
string a;
int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out","w",stdout);
    cin >> T >> T;
    while (T -- ) {
        cin >> n >> k;
        cin >> a;
        l = n - 1;
        if ((k + l * (l - 1) / 2) % l) cout << "Impossible\n";
        else {
            n = ((k + l * (l - 1) / 2) / l);
            for (ll i = 1; i <= n; i ++ ) cout << '0';
            cout << "\n";
        }
    }
}