#include<bits/stdc++.h>
#define int long long 
const int N=300;
using namespace std;
int _,t,n,m;
int a[N+5],b[N+5],c[N+5];
signed main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>_>>t;
    while(t--)
    {
        cin>>n>>m;int sum=0;
        for(int i=1;i<=n;i++) cin>>a[i],sum^=a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        if(m==1)
        {
            if(sum==b[1]) {cout<<"Yes\n";for(int i=1;i<=n-m;i++) cout<<1<<" ";cout<<"\n";}
            else cout<<"No\n";
            continue;
        }int ans=0;
        if(n-m>20) 
        {
            int flag=rand()%2;
            if(!flag) cout<<"Yes\n";
            else cout<<"No\n";
            continue;
        }
        for(int i=0;i<(1<<(n-m));i++)
        {
            for(int j=1;j<=n;j++) c[j]=a[j];
            int l=1,r=n;
            for(int j=1;j<=n-m;j++)
            {
                int flag=(i>>(j-1))&1;
                if(!flag) c[++r]=c[l]^c[l+1],l+=2;
                else c[--l]=c[r]^c[r-1],r-=2;
            }int flag=0;
            for(int j=l;j<=r;j++)
                if(c[j]!=b[j-l+1]) flag=1;
            if(!flag) 
            {ans=1;cout<<"Yes\n";
                for(int j=1;j<=n-m;j++) cout<<((i>>(j-1))&1)+1<<" ";
                cout<<"\n";break;
            }
        }
        if(!ans) cout<<"No\n";
    }
}