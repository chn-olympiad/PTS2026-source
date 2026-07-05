#include <bits/stdc++.h>
using namespace std;
const int MAXN=505;
int C,t,n,m,a[MAXN],b[MAXN];
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>C>>t;
    while (t--)
    {
        cin>>n>>m;
        int tmp1=0,tmp2=0;
        for (int i=1;i<=n;i++)
        {
            tmp1^=a[i];
        }
        for (int i=1;i<=m;i++)
        {
            tmp2^=b[i];
        }
        if (tmp1!=tmp2) 
        {
            cout<<"No"<<'\n';
        }
        else
        {
            cout<<"Yes"<<'\n';
            for (int i=1;i<=n-m;i++)
            {
                cout<<1<<' ';
            }
        }
        cout<<'\n';
    }
    return 0;
}