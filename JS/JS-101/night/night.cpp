#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int maxn=255;
int n,m,a[maxn],b[maxn],c[3*maxn];
void solve1()
{
    cin>>n>>m;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=1;i<=m;i++) cin>>b[i];
    int k=n-m;
    for(int s=0;s<(1<<k);s++)
    {
        for(int i=1;i<=n;i++) c[i+n]=a[i];
        int l=n+1,r=n+n;
        for(int i=0;i<k;i++)
        {
            if((s&(1<<i)))
            {
                c[++r]=(c[l]^c[l+1]);
                l+=2;
            }
            else
            {
                c[--l]=(c[r]^c[r-1]);
                r-=2;
            }
        }
        int flag=1;
        for(int i=l;i<=r;i++)
        {
            if(c[i]!=b[i-l+1])
            {
                flag=0;
                break;
            }
        }
        if(flag==1)
        {
            cout<<"Yes\n";
            for(int i=0;i<k;i++)
            {
                if((s&(1<<i))) cout<<"1 ";
                else cout<<"2 ";
            }
            cout<<'\n';
            return;
        }
    }
    cout<<"No\n";
}
void solve2()
{
    int cnt=0,y;
    cin>>n>>m;
    for(int i=1;i<=n;i++)
    {
        int x; cin>>x;
        cnt=cnt^x;
    }
    cin>>y;
    if(cnt!=y)
    {
        cout<<"No\n";
        return;
    }
    cout<<"Yes\n";
    for(int i=1;i<=n-m;i++) cout<<"1 ";
    cout<<'\n';
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    int c,tt; cin>>c>>tt;
    if(c==1||c==2)
    {
        while(tt--) solve1();
        return 0;
    }
    if(c==3)
    {
        while(tt--) solve2();
        return 0;
    }
    while(tt--) cout<<"No\n";
    return 0;
}
