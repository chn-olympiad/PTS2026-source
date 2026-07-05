#include<iostream>
using namespace std;
int a[305],b[305],op[305],c[1005];
int flag,n,m;
bool check()
{
    int h=n+1,t=n*2;
    for(int i=1;i<=n;i++)
        c[i+n]=a[i];
    for(int i=1;i<=n-m;i++)
    {
        if(op[i]==1)
        {
            c[++t]=(c[h]^c[h+1]);
            h=h+2;
        }
        else
        {
            h--;
            c[h]=(c[t]^c[t-1]);
            t=t-2;
        }
    }
    for(int i=1;i<=m;i++)
        if(b[i]!=c[i+h-1])
            return 0;
    cout<<"Yes\n";
    for(int i=1;i<=n-m;i++)
        cout<<op[i]<<" ";
    cout<<endl;
    return 1;
}
void dfs(int k)
{
    if(k>n-m)
    {
        flag=check();
        return ;
    }
    op[k]=1;
    dfs(k+1);
    if(flag)
        return ;
    op[k]=2;
    dfs(k+1);
    if(flag)
        return ;
    return ;
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int sum1,c,T,i,sum2;
    cin>>c>>T;
    while(T--)
    {
        cin>>n>>m;
        for(i=1;i<=n;i++)
            cin>>a[i];
        for(i=1;i<=m;i++)
            cin>>b[i];
        sum1=sum2=0;
        for(i=1;i<=n;i++)
            sum1=(sum1^a[i]);
        for(i=1;i<=m;i++)
            sum2=(sum2^b[i]);
        if(sum1!=sum2)
        {
            cout<<"No\n";
            continue;
        }
        if(m==1)
        {
            cout<<"Yes\n";
            for(int j=1;j<=n-m;j++)
                cout<<1<<" ";
            cout<<"\n";
            continue;
        }
        flag=0;
        dfs(1);
        if(flag==0)
            cout<<"No\n";
    }
    return 0;
}
