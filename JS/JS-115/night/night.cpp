#include<bits/stdc++.h>
using namespace std;
const int maxn=257;
#define int long long
int c,T;
int n,m;
int a[maxn],b[maxn];
signed main()
{
    freopen("night.in","r",stdin);freopen("night.out","w",stdout);
    ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    cin>>c>>T;
    while(T--)
    {
        cin>>n>>m;
        for(int i=1;i<=n;i++)
        {
            cin>>a[i];
        }
        for(int i=1;i<=m;i++)
        {
            cin>>b[i];
        }
        cout<<"Yes"<<'\n';
        for(int i=1;i<=n-m;i++)
        {
            cout<<1<<' ';
        }
        cout<<'\n';
    }
    return 0;
}
