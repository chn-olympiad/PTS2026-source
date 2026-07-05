#include<bits/stdc++.h>
using namespace std;
const int N=255;
int a[N],b[N],n,m,ans[N<<1],now[N<<1],l[N<<1],r[N<<1],sum[N];
bool dfs(int c)
{
    if(c==n-m+1)
    {
        int tot=n,i,j,en=2*n+1,f;
        for(i=0;i<=n;i++)
        {
            l[i]=i-1;
            r[i]=i+1;
            if(i<=n)
            now[i]=a[i];
        }
        l[en]=n;
        r[n]=en;
        // for(i=1;i<=n-m;i++)
        // {
        //     cout<<ans[i]<<" ";
        // }
        // cout<<"\n";
        for(i=1;i<=n-m;i++)
        {
            if(ans[i]==1)
            {
                int x=now[r[0]]^now[r[r[0]]];
                // cout<<x<<" "<<now[r[0]]<<" "<<now[r[r[0]]]<<"\n";
                r[0]=r[r[r[0]]];
                l[r[0]]=0;
                tot++;
                r[l[en]]=tot;
                l[tot]=l[en];
                l[en]=tot;
                r[tot]=en;
                now[tot]=x;
            }
            else
            {
                int x=now[l[en]]^now[l[l[en]]];
                // cout<<x<<" "<<now[l[en]]<<" "<<now[l[l[en]]]<<"\n";
                r[l[l[l[en]]]]=en;
                l[en]=l[l[l[en]]];
                tot++;
                l[r[0]]=tot;
                r[tot]=r[0];
                r[0]=tot;
                l[tot]=0;
                now[tot]=x;
            }
        }
        f=1;
        for(i=r[0],j=0;;i=r[i])
        {
            j++;
            if(j>m) break;
            // cout<<now[i]<<' '<<b[j]<<"\n";
            if(now[i]!=b[j])
            {
                f=0;
                break;
            }
        }
        return f;
    }
    int f=0;
    for(int i=1;i<=2;i++)
    {
        ans[c]=i;
        f=dfs(c+1);
        if(f) return 1;
    }
    return f;
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int i,j,l,r,o,s=0,k,x,y,t;
    cin>>o>>t;
    while(t--)
    {
        //a[N],b[N],n,m,ans[N<<1],now[N<<1],l[N<<1],r[N<<1],f=1;
        cin>>n>>m;s=0;
        for(i=1;i<=n;i++)
        {
            cin>>a[i];
        }
        for(i=1;i<=m;i++)
        {
            cin>>b[i];
        }
        if(n<=16)
        {
            s=dfs(1);
            if(s==0)
            {
                cout<<"No\n";
            }
            else
            {
                cout<<"Yes\n";
                for(i=1;i<=n-m;i++)
                {
                    cout<<ans[i]<<" ";
                }
                cout<<"\n";
            }
            continue;
        }
        else if(m==1)
        {
            for(i=1;i<=n;i++)
            {
                a[i]^=a[i-1];
            }
            if(a[n]==b[1])
            {
                cout<<"Yes\n";
                for(i=1;i<=n-m;i++)
                {
                    cout<<1<<" ";
                }
                cout<<"\n";
            }
            else
            {
                cout<<"No\n";
            }
        }
        else if(m==2)
        {
            for(i=1;i<=n;i++)
            {
                sum[i]=sum[i-1]^a[i];
            }
            int f=0;
            for(i=1;i<=n;i++)
            {
                for(j=i;j<=n;j++)
                {
                    if(sum[j]^sum[i-1]==b[1]||sum[j]^sum[i-1]==b[2])
                    {
                        l=i-1;
                        r=n-j;
                        if(l+r==0)
                        {
                            continue;
                        }
                        f=1;
                        while(l+r!=1)
                        {
                            if(l==r&&l==1)
                            {
                                f=0;
                                break;
                            }
                            if(l>r)
                            {
                                r+=l/2;
                                l%=2;
                            }
                            else
                            {
                                l+=r/2;
                                r%=2;
                            }
                        }
                        if(!f) continue;
                        if((sum[j]^sum[i-1]==b[1]&&r!=0&&sum[n]^sum[j]^sum[i-1]==b[2]||sum[j]^sum[i-1]==b[2]&&l!=0&&sum[n]^sum[j]^sum[i-1]==b[1]))
                        {
                            break;
                        }
                        else
                        {
                            f=0;
                        }
                    }
                }
                if(f) break;
            }
            if(!f)
            {
                cout<<"No\n";
                continue;
            }
            l=i-1;
            r=n-j;
            cout<<"Yes\n";
            f=1;
            while(l+r!=1)
            {
                if(l==r&&l==1)
                {
                    f=0;
                    break;
                }
                if(l>r)
                {
                    for(i=1;i<=l/2;i++)
                    {
                        cout<<1<<" ";
                    }
                    r+=l/2;
                    l%=2;
                }
                else
                {
                    for(i=1;i<=r/2;i++)
                    {
                        cout<<2<<" ";
                    }
                    l+=r/2;
                    r%=2;
                }
            }
            cout<<"\n";
        }
    }
    return 0;
}