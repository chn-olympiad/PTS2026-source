#include <iostream>
using namespace std;
int cid,T;
int n,m;
long long a[100005],b[100005];
void work()
{
    long long sum=0;
    for(int i=1;i<=n;i++) sum^=a[i];
    if(sum!=b[1])
    {
        cout<<"No"<<endl;
        return;
    }
    cout<<"Yes"<<endl;
    for(int i=1;i<=n-m;i++) cout<<1<<" ";
    cout<<endl;
}
int op[100005],ans[100005];
long long tmp[100005];
bool flag=false;
void dfs(int x)
{
    if(flag) return;
    if(x>n-m)
    {
        for(int i=1;i<=n;i++) tmp[i+n]=a[i];
        int l=n+1,r=n+n;
        for(int i=1;i<=n-m;i++)
        {
            if(op[i]==1)
            {
                r++;
                tmp[r]=tmp[l]^tmp[l+1];
                l+=2;
            }
            if(op[i]==2)
            {
                l--;
                tmp[l]=tmp[r]^tmp[r-1];
                r-=2;
            }
        }
        bool check=true;
        for(int i=l;i<=r;i++)
        {
            if(tmp[i]!=b[i-l+1]) check=false;
        }
        if(check==false) return;
        for(int i=1;i<=n-m;i++) ans[i]=op[i];
        flag=true;
        return;
    }
    op[x]=1;
    dfs(x+1);
    op[x]=2;
    dfs(x+1);
}
void work2()
{
    flag=false;
    dfs(1);
    if(flag==false)
    {
        cout<<"No"<<"\n";
        return;
    }
    cout<<"Yes"<<"\n";
    for(int i=1;i<=n-m;i++) cout<<ans[i]<<" ";
    cout<<"\n";
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>cid>>T;
    while(T--)
    {
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        if(cid==3)
        {
            work();
            continue;
        }
        work2();
    }
    return 0;
}
