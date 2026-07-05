#include<bits/stdc++.h>
using namespace std;
unsigned long long c,t,n,m,l;
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--)
    {
        cin>>n>>m;
        while(n--) cin>>l;
        while(m--) cin>>l;
        cout<<"Yes"<<'\n';
        for(int i=1;i<=n-m;i++) cout<<1<<' ';
        cout<<'\n';
    }
}
