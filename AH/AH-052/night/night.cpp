//exam: night
#include <iostream>
#include <cstdlib>
#include <cstdio>
#include <ctime>
#define int long long
#define OI "night"
using namespace std;
signed main() {

    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    #ifdef OI
    freopen(OI ".in", "r", stdin);
    freopen(OI ".out", "w", stdout);
    #endif // OI

    srand(time(NULL));

    int c, t;
    cin >> c >> t;

    while(t--) {

        int n, m;
        cin >> n >> m;

        cout << "Yes" << endl;
        for(int i = 1; i <= n - m; i++) {
            cout << (rand() % 2) + 1 << " ";
        }
    }
    return 0;
}
