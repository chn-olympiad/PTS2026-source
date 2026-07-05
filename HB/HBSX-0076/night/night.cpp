#include<bits/stdc++.h>
using namespace std;
long long n,t,m,bs[505],a[505],b[505],l,r;
bool k;
void dfs(long long jb)
{
    if(jb>n-m)
    {
        bool bj=1;
        for(long long i=1;i<=m;i++)
        {
            if(a[i+l-1]!=b[i])
            {
                bj=0;
                break;
            }
        }
        if(bj)
        {
            cout<<"Yes"<<endl;
            k=1;
            for(long long i=1;i<jb;i++)
            {
                cout<<bs[i]<<" ";
            }
            cout<<endl;
        }
        return;
    }
    long long zyb[505];
    for(long long i=l;i<=r;i++)
    {
        zyb[i]=a[i];
    }
    a[++r]=a[l+1]^a[l+2];
    l=l+2;
    bs[jb]=1;
    dfs(jb+1);
    l=l-2;
    r=r-1;
    for(long long i=l;i<=r;i++)
    {
        a[i]=zyb[i];
    }
    a[--l]=a[r-1]^a[r-2];
    r=r-2;
    bs[jb]=2;
    if(k)
    {
        return;
    }
    dfs(jb+1);
    r=r+2;
    l=l+1;
    return;
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>n>>t;
    while(t--)
    {
        cin>>n>>m;
        for(long long i=1;i<=n;i++)
        {
            cin>>a[i];
        }
        for(long long i=1;i<=m;i++)
        {
            cin>>b[i];
        }
        l=1;
        r=n;
        k=0;
        dfs(1);
        if(k==0)
        {
            cout<<"No"<<endl;
        }
    }
    return 0;
}
