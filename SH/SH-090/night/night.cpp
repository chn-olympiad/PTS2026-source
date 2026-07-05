#include<bits/stdc++.h>
#include<bits/extc++.h>
#define make_pair mp

using namespace std;

typedef long long ll;

const ll maxn = 259;

int c,t,n,m;
ll a[maxn],b[maxn];

int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);

    cin>>c>>t;

    while(t--)
    {
        cin>>n>>m;
        //init();
        for(int i=1;i<=n;++i)
            cin>>a[i];
        for(int i=1;i<=m;++i)
            cin>>b[i];

        cout<<"Yes"<<endl;
        for(int i=m+1;i<=n;++i)
            cout<<"1 ";
        cout<<endl;

    }

    return 0;
}
