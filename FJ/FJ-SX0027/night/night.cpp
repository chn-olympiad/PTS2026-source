#include<bits/stdc++.h>
using namespace std;
long long C,T,n,m,a[333],b[333],xl[333],kgg,c[3333],sum;
void check()
{
    if(kgg==1)
    {
        return;
    }
    for(long long i=1;i<=n;i++)
    {
        c[1000+i]=a[i];
    }
    long long l=1001,r=1000+n;
    for(long long i=1;i<=n-m;i++)
    {
        if(xl[i]==1)
        {
            c[r+1]=c[l]^c[l+1];
            l+=2;
            r++;
        }
        else
        {
            c[l-1]=c[r]^c[r-1];
            r-=2;
            l--;
        }
    }
    long long kg=0;
    for(long long i=1;i<=m;i++)
    {
        if(c[l+i-1]!=b[i])
        {
            kg=1;
            break;
        }
    }
    if(kg==0)
    {
        cout<<"Yes\n";
        for(long long i=1;i<=n-m;i++)
        {
            cout<<xl[i]<<' ';
        }
        cout<<endl;
        kgg=1;
    }
}
void dfs(long long x)
{
    if(x==n-m+1)
    {
        check();
        return;
    }
    xl[x]=1;
    dfs(x+1);
    xl[x]=2;
    dfs(x+1);
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>C>>T;
    for(long long qwer=1;qwer<=T;qwer++)
    {
        cin>>n>>m;
        sum=0;
        for(long long i=1;i<=n;i++)
        {
            cin>>a[i];
            sum^=a[i];
        }
        for(long long i=1;i<=m;i++)
        {
            cin>>b[i];
        }
        if(C==3)
        {

            if(sum==b[1]){
            cout<<"Yes\n";
            for(long long i=1;i<=n-m;i++)
            {
                cout<<a<<' ';
            }
            cout<<endl;}else{cout<<"No\n";}
        }
        kgg=0;
        dfs(1);
        if(kgg==0)
        {
            cout<<"No\n";
        }
    }
}