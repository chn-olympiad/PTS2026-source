#include<bits/stdc++.h>
using namespace std;
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.in","w",stdout);
    int C;
    cin>>C;
    int n,q;
    cin>>n;
    int u,v;
    for(int i=1;i<=n;i++)
    {
        cin>>u>>v;
    }
    cin>>q;
    int a,b,c,d,e;
    for(int i=1;i<=q;i++)
    {
        cin>>a>>b>>c>>d>>e;
        cout<<((a+b+c+d+e)&1)<<"\n";
    }
    return 0;
}
