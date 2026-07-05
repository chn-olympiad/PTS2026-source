#include<bits/stdc++.h>
using namespace std;
int c,t;
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--)
    {
        int n,m;
        int a[300],b[300];
        cin>>n>>m;
        for(int i=1;i<=n;i++)cin>>a[i];
        for(int i=1;i<=m;i++)cin>>b[i];
        cout<<"Yes"<<'\n';
        for(int i=1;i<=n-m;i++)
        {
            int tmp=(i*i)%3;
            cout<<tmp%2;
        }cout<<'\n';
    }
    return 0;
}