#include <bits/stdc++.h>
#define loop(a,b)  for (int a = 1 ; a <= b ; ++a)
#define lop(a,b,c) for (int a = b ; a <= c ; ++a)
using namespace std;
int vis[100005];
signed main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int n,rt=0;
    cin >> n;
    cin >> n;
    loop(i,n-1)
    {
        int x,y;
        cin >> x >> y;
        if (++vis[x]>=2) rt=x;
        if (++vis[y]>=2) rt=y;
    }
    int T;
    cin >> T;
    while (T--)
    {
        cout << 0 << endl;
        int s,t,ox,oy,r;
        if (t==rt) swap(s,t);
        if (s==rt)
        {

        }
    }
    return 0;
}
