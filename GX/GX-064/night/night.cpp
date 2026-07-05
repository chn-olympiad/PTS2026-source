#include <bits/stdc++.h>
using namespace std;
int c,t,n,m;
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--)
    {
        cin>>n>>m;
        char x;string a="",b="";
        for(int i=1;i<=n;++i)
        {
            cin>>x;
            a+=x;
        }
        for(int i=1;i<=m;++i)
        {
            cin>>x;
            b+=x;
        }
        if(m==n&&a!=b)
        {
            cout<<"No"<<"\n";
            continue;
        }
        cout<<"Yes\n";
        for(int i=1;i<=n-m;++i)
            cout<<1<<" ";
        cout<<"\n";
    }
    return 0;
}
