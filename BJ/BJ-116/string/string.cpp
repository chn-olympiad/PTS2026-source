#include<bits/stdc++.h>
using namespace std;
const int N=20005;
int a[N],tot,n,k,en,vv[N];
bool dfs(int c)
{
    if(c==en+1)
    {
        int sum=0,i,j,f=0;
        // for(i=1;i<=en;i++)
        // {
        //     cout<<vv[i];
        // }
        // cout<<"\n";
        for(i=1;i<=en;i++)
        {
            int now=0;
            for(j=i;j<=en;j++)
            {
                now++;
                if(a[now]!=vv[j])
                {
                    break;
                }
                if(now!=n)
                sum++;
            }
            if(now>n||j>en&&now==n&&a[now]==vv[en])
            {
                f=1;
            }
            if(a[now]>vv[j])
            {
                sum+=(en-j+1);
            }
            if(sum>k) return 0;
        }
        // cout<<sum<<" "<<f<<"\n";
        return sum==k&&f;
    }
    bool f=0;int i;
    for(i=0;i<=1;i++)
    {
        vv[c]=i;
        f=dfs(c+1);
        if(f) return f;
    }
    return f;
}
int ans[N],f[N],z[N],la[N];
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int i,j,m,l,r,o,s=0,x,y,t,inf;char c;
    cin>>o>>t;
    while(t--)
    {
        tot=0;
        memset(a,-1,sizeof(a));
        cin>>n>>k;
        for(i=1;i<=n;i++)
        {
            cin>>c;
            a[i]=c-'0';
            ans[i]=a[i];
        }
        if(o<=3)
        {
            bool f=0;
            for(i=n;i<=15;i++)
            {
                en=i;
                f=dfs(1);
                if(f) break;
            }
            if(f)
            {
                for(j=1;j<=i;j++)
                {
                    cout<<vv[j];
                }
                cout<<"\n";
            }
            else
            cout<<"Impossible\n";    
        }
        else if(o>=4&&o<=6)
        {
            tot=n;
            if(n==1&&k!=0)
            {
                cout<<"Impossible\n";
                continue;
            }
            if(n==1)
            {
                cout<<"0\n";
                continue;
            }
            int sum=(2+n)*(n-1)/2;
            if(sum>k)
            {
                cout<<"Impossible\n";
                continue;
            }
            k-=sum;
            while(k>=sum)
            {
                k-=sum;
                ans[++tot]=0;
            }
            for(i=1;i<=n;i++)
            {
                z[i]=z[i-1]+i;
            }
            memset(f,0x3f,sizeof(f));
            inf=f[0];
            f[0]=0;
            for(i=0;i<=k;i++)
            {
                if(f[i]==-1)
                {
                    continue;
                }
                for(j=1;j<=n;j++)
                {
                    if(i+z[j]>k) break;
                    if(f[i+z[j]]>f[i]+j+1)
                    {
                        f[i+z[j]]=f[i]+j+1;
                        la[i+z[j]]=j;
                    }
                }
            }
            while(k)
            {
                ans[tot]=1;
                tot++;
                for(i=tot+1;i<=tot+la[k];i++)
                {
                    ans[i]=0;
                }
                tot+=la[k];
                k=k-z[la[k]];
            }
            for(i=1;i<=tot;i++)
            {
                cout<<ans[i];
            }
            cout<<"\n";
        }
    }
    return 0;
}