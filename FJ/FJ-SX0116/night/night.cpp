#include<bits/stdc++.h>
using namespace std;
int a[256],b[256],c[256];
void solve()
{
    int n,m;
    cin>>n>>m;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=1;i<=m;i++) cin>>b[i];
    if(m==1)
    {
        int js=0;
        for(int i=1;i<=n;i++) js^=a[i];
        if(js==b[1])
        {
            cout<<"Yes\n";
            for(int i=1;i<=n-1;i++) cout<<'1';
            cout<<'\n';
        }
        else cout<<"No\n";
        return;
    }
    for(int i=0;i<(1<<n-m);i++)
    {
        for(int j=1;j<=n;j++) c[j]=a[j];
        for(int j=1,len=n;j<=n-m;j++,len--)
            if((i>>j-1)&1)
            {
                int tmp=c[len-1]^c[len];
                for(int k=len;k>=1;k--) c[k+1]=c[k];
                c[1]=tmp;
            }
            else
            {
                int tmp=c[1]^c[2];
                for(int k=3;k<=len;k++) c[k-2]=c[k];
                c[len-1]=tmp;
            }
        int pd=1;
        for(int j=1;j<=m;j++)
            if(b[j]!=c[j])
            {
                pd=0;
                break;
            }
        if(pd)
        {
            cout<<"Yes\n";
            for(int j=1;j<=n-m;j++)
                if((i>>j-1)&1) cout<<"2 ";
                else cout<<"1 ";
            cout<<'\n';
            return;
        }
    }
    cout<<"No\n";
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    int c,t;
    cin>>c>>t;
    while(t--) solve();
    return 0;
}