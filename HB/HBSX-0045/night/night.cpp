#include<bits/stdc++.h>
using namespace std;
int n,m;
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int C,T;
    cin>>C>>T;
    while(T--)
    {
        cin>>n>>m;
        int t,xor1=0,xor2=0;
        for(int i=1;i<=n;i++)
        {
            cin>>t;
            xor1^=t;
        }
        for(int i=1;i<=m;i++)
        {
            cin>>t;
            xor2^=t;
        }
        if(xor1==xor2)
        {
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)
            {
                cout<<"1 ";
            }
            cout<<"\n";
        }
        else
        {
            cout<<"No\n";
        }
    }
    return 0;
}
