#include<bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
const int N=1e4+10,mod=998244353;
int a[N],b[N],c[N],l,r;
void run()
{
    int n,m,cnt=0;
    cin>>n>>m;
    for(int i=1;i<=n;i++)cin>>a[i];
    for(int i=1;i<=m;i++)cin>>b[i];
    for(int i=1;i<=n;i++)cnt^=a[i];
    for(int i=1;i<=m;i++)cnt^=b[i];
    if(cnt)
    {
        cout<<"No\n";
        return;
    }
    if(n<=16)
    {
        for(int i=0;i<(1<<n-m);i++)
        {
            l=n,r=n+n-1;
            for(int j=1;j<=n;j++)c[j+n-1]=a[j];
            for(int j=0;j<n-m;j++)
            {
                if(i&(1<<j))c[++r]=c[l]^c[l+1],l+=2;
                else c[--l]=c[r]^c[r-1],r-=2;
            }
            int flag=1;
            for(int k=l;k<=r;k++)
            {
                if(c[k]!=b[k-l+1])flag=0;
            }
            if(flag)
            {
                cout<<"Yes\n";
                for(int j=0;j<n-m;j++)
                {
                    if(i&(1<<j))cout<<"1 ";
                    else cout<<"2 ";
                }
                cout<<endl;
                return;
            }
        }
    }
    if(m==1)
    {
        cout<<"Yes\n";
        for(int i=1;i<n;i++)cout<<"1 ";
        cout<<endl;
        return;
    }
    cout<<"No\n";
}
signed main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(NULL);cout.tie(NULL);
    int c,t;
    cin>>c>>t;
    while(t--)run();
    return 0;
}