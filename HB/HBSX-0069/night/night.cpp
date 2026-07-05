#include <bits/stdc++.h>
using namespace std;
const int N = 310;
int n, m;
int a[N], b[N], s[N];

int main()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);    
    // freopen("1.txt", "r", stdin);
    // freopen("1.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    int c, T;
    cin >> c >> T;
    while (T -- )
    {
        cin >> n >> m;
        for (int i = 1; i <= n; i ++ ) cin >> a[i], s[i] = s[i - 1] ^ a[i];
        for (int i = 1; i <= m; i ++ ) cin >> b[i];
        if (m == 1)
        {
            if (s[n] == b[1]) 
            {
                cout << "Yes" << endl;
                for (int i = 1; i <= n - 1; i ++ ) cout << 1 << ' ';
                cout << endl;
            }
            else cout << "No" << endl;
            continue;
        }
    }

    return 0;
}
