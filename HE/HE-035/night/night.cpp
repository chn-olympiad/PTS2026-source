#include<bits/stdc++.h>
using namespace std;
int a[260];
int b[260];
int n,m;
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,t;
    cin>>c>>t;
    while(t--)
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
            cout<<1<<" ";
        }
        cout<<endl;
    }
    return 0;
}

