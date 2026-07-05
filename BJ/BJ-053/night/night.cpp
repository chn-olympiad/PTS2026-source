#include<bits/stdc++.h>
using namespace std;
int n,m;
int a[210],b[210];
int now[210];
bool flag;
int tot,ans[210];
void dfs(int l,int r)
{
    if(flag) return;
    if(r-l+1==m)
    {
        bool ok=1;
        for(int i=l; i<=r; ++i) ok&=(now[i]==b[i-l+1]);
        if(ok)
        {
            flag=1; cout<<"Yes\n";
            for(int i=1; i<=tot; ++i) cout<<ans[i]<<(i==tot?"":" ");
            cout<<'\n';
        }
        return;
    }
    int x1=now[l],x2=now[l+1];
    now[r+1]=x1^x2,ans[++tot]=1,dfs(l+2,r+1);
    now[l]=x1,now[l+1]=x2,--tot;
    x1=now[r-1],x2=now[r];
    now[l-1]=x1^x2,ans[++tot]=2,dfs(l-1,r-2);
    now[r-1]=x1,now[r]=x2,--tot;
}
int main()
{
    //system("diff night2.out night2.ans");return 0;
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int testid,t; cin>>testid>>t; while(t--)
    {
        cin>>n>>m;
        for(int i=1; i<=n; ++i) cin>>a[i];
        for(int i=1; i<=m; ++i) cin>>b[i];
        if(n<=16)
        {
            for(int i=n+1; i<=2*n; ++i) now[i]=a[i-n];
            flag=0; tot=0; dfs(n+1,2*n);
            if(!flag) cout<<"No\n";
            continue;
        }
        if(m==1)
        {
            int sum1=0,sum2=0;
            for(int i=1; i<=n; ++i) sum1^=a[i];
            for(int i=1; i<=m; ++i) sum2^=b[i];
            if(sum1==sum2)
            {
                cout<<"Yes\n";
                for(int i=1; i<=n-m; ++i) cout<<1<<' ';
                cout<<'\n';
            }
            else cout<<"No\n";
            continue;
        }
    }
    return 0;
}
