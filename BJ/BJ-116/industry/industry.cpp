#include<bits/stdc++.h>
using namespace std;
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int i,j,k,n,m,l,r,x,y,o,s=0;
    cin>>o;
    cin>>n;
    for(i=1;i<n;i++) cin>>x>>y;
    cin>>m;
    for(i=1;i<=m;i++)
    {
        cin>>x>>y>>l>>r>>o;
        cout<<(x+y+l+r+o)%2<<"\n";
    }
    return 0;
}