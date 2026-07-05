#include <bits/stdc++.h>
using namespace std;
int c,T;
int n,k;
string s;
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin >> c >> T;
    while(T--)
    {
        cin >> n >> k >> s;
        if(c>=4 && c <=9)
        {
            if(n*(n+1)/2-1 > k)
            {
                cout << "Impossible" << endl;
            }
        }
    }
    return 0;
}
