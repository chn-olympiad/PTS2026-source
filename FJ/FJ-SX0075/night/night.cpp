#include <bits/stdc++.h>
using namespace std;
int c,T,n,m;
int a[300],b[300];
int asa,asb;
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin >> c >> T;
    while(T--)
    {
        cin >> n >> m;
        asa = asb = 0;
        for(int i=1; i<=n; i++)
        {
            cin >> a[i];
            asa ^= a[i];
        }
        for(int i=1; i<=n; i++)
        {
            cin >> b[i];
            asb ^= b[i];
        }
        if(asa != asb)
        {
            cout << "No" << endl;
            continue;
        }
        if(m == 1)
        {
            cout << "Yes" << endl;
            for(int i=1; i<=n-m; i++) cout << "1 ";
            cout << endl;
            continue;
        }
        if(n == m)
        {
            bool flag = 1;
            for(int i=1; i<=n; i++)
            {
                if(a[i] != b[i])
                {
                    flag = 0;
                    break;
                }
            }
            if(flag) cout << "Yes" << endl << endl;
            else cout << "No" << endl;
            continue;
        }
        cout << "Yes" << endl;
        for(int i=1; i<=n-m; i++) cout << 1 << " ";
        cout << endl;
    }
    return 0;
}
