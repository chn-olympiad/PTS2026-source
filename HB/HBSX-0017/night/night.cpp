#include <iostream>
#include <vector>
#define ll long long
#define mod 998244353
using namespace std;

int C, T;
int n, m, a[500], b[500], c[5000];

int main()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    cin >> C >> T;
    while (T--)
    {
        cin >> n >> m;
        int tt = 0, _  = 0;
        for (int i = 1; i <= n; i++) cin >> a[i], tt ^= a[i];
        for (int i = 1; i <= m; i++) cin >> b[i];
        if (m == 1)
        {
            if (tt == b[1])
            {                                   
                cout << "Yes'\n";
                for (int i = 1; i <= n-m; i++) cout << "1 ";
                cout << '\n';
            }
            else cout << "No\n";
            continue;
        }
        if (n == m)
        {
            _ = 1;
            for (int j = 1; j <= n; j++)
            {
                if (a[j] != b[j]) 
                { 
                    _ = 0; cout << "No\n";
                    break;
                }
            }
            if (_) cout << "Yes\n\n";
            continue;
        }
        for (int i = 0; i < (1<<(n-m)); i++)
        {
            for (int j = 1; j <= n; j++) c[j+1000] = a[j];
            int l = 1001, r = 1000+n;
            for (int j = 0; j < (n-m); j++)
            {           
                // cout << ((i>>j)&1); 
                if ((i>>j)&1)
                {
                    c[--l] = c[r] ^ c[r-1];
                    r -= 2;
                }
                else
                {
                    c[++r] = c[l+1] ^ c[l];
                    l += 2;
                }
            }
            // cout << '\n';
            bool f = 1;
            for (int j = l; j <= r; j++)
            {
                if (c[j] != b[j-l+1]) 
                { 
                    f = 0;
                    break;
                }
            }
            if (f)
            {
                cout << "Yes\n", _ = 1;
                for (int j = 0; j < (n-m); j++) cout << ((i>>j)&1)+1 << " ";
                cout << '\n';
                break;
            }
        }
        if (!_) cout << "No\n";
    }
    return 0;
    
}
//g++ night.cpp -Wall -O2 -std=c++14 -o night ; time ./night