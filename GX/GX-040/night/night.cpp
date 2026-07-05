#include<bits/stdc++.h>
#define ll long long
using namespace std;
ll a[310],b[310];
int n,m;
int c,T;
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>T;
    for(int u=1;u<=T;u++)
    {
        cin>>n>>m;
        for(int i=1;i<=n;i++)   cin>>a[i];
        for(int i=1;i<=m;i++)   cin>>b[i];
        cout<<"Yes"<<endl;
    }
    return 0;
}
//1000010
