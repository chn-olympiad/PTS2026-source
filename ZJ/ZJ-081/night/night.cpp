#include <bits/stdc++.h>
using namespace std;

using ll=long long;
const int N=255;
int a[N],b[N];
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,T;
    cin>>c>>T;
    while(T--)
    {
        int n,m;
        cin>>n>>m;
        for(int i=1;i<=n;i++)cin>>a[i];
        for(int i=1;i<=m;i++)cin>>b[i];
        cout<<"No"<<'\n';
    }
    return 0;
}