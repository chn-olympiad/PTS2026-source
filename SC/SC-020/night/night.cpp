#include<bits/stdc++.h>
using namespace std;

int cid,T,n,m,a[251],b[251],c[3001],vis[251],vis1[251],f[251][251],s[251],xa,xb;
vector<int>ans;

int solve(vector<int>vec)
{
    int V=1000,l=V+1,r=V+n;
    for(int i=1;i<=n;i++)
        c[i+V]=a[i];
    for(int t:vec)
        if(t==1)
            c[++r]=c[l]^c[l+1],
            l+=2;
        else
            c[--l]=c[r-1]^c[r],
            r-=2;
    int flag=1;
    for(int i=1;i<=m;i++)
        flag&=b[i]==c[i+l-1];
    return flag;
}

int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false),cin.tie(0);
    cin>>cid>>T;
    while(T--)
    {
        cin>>n>>m;
        xa=xb=0;
        for(int i=1;i<=n;i++)
            cin>>a[i],
            xa^=a[i];
        for(int i=1;i<=m;i++)
            cin>>b[i],
            xb^=b[i];
        if(xa!=xb)
        {
            cout<<"No\n";
            continue;
        }
        if(cid==3)
        {
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)
                cout<<1<<" ";
            cout<<"\n";
        }
        if(m==2)
        {
            int flag=1;
            for(int l=1;l<=n&&flag;l++)
            {
                int now=0;
                for(int r=l;r<=n&&flag;r++)
                {
                    now^=a[r];
                    int x=l-1,y=n-r,z=r-l+1,w=0;
                    while(x>1||y>1)
                    {
                        y+=x/2;
                        x&=1;
                        x+=y/2;
                        y&=1;
                    }
                    while(z>1||w>1)
                    {
                        z+=w/2;
                        w&=1;
                        w+=z/2;
                        z&=1;
                    }
                    if((x&&y)||(z&&w))
                        continue;
                    if(x&&((w&&now==b[1])||(z&&now==b[2])))
                    {
                        cout<<"Yes\n";
                        x=l-1,y=n-r,z=r-l+1,w=0;
                        while(x>1||y>1)
                        {
                            for(int i=0;i<x/2;i++)
                                cout<<1<<" ";
                            y+=x/2;
                            x&=1;
                            for(int i=0;i<y/2;i++)
                                cout<<2<<" ";
                            x+=y/2;
                            y&=1;
                        }
                        while(z>1||w>1)
                        {
                            for(int i=0;i<w/2;i++)
                                cout<<1<<" ";
                            z+=w/2;
                            w&=1;
                            for(int i=0;i<z/2;i++)
                                cout<<2<<" ";
                            w+=z/2;
                            z&=1;
                        }
                        flag=0;
                    }
                    else if(y&&((z&&now==b[1])||(w&&now==b[2])))
                    {
                        cout<<"Yes\n";
                        x=l-1,y=n-r,z=r-l+1,w=0;
                        while(x>1||y>1)
                        {
                            for(int i=0;i<x/2;i++)
                                cout<<1<<" ";
                            y+=x/2;
                            x&=1;
                            for(int i=0;i<y/2;i++)
                                cout<<2<<" ";
                            x+=y/2;
                            y&=1;
                        }
                        while(z>1||w>1)
                        {
                            for(int i=0;i<w/2;i++)
                                cout<<2<<" ";
                            z+=w/2;
                            w&=1;
                            for(int i=0;i<z/2;i++)
                                cout<<1<<" ";
                            w+=z/2;
                            z&=1;
                        }
                        flag=0;
                    }
                }
            }
            if(flag)
                cout<<"No\n";
            else
                cout<<"\n";
            continue;
        }
        if(n-m<=16)
        {
            int flag=1;
            for(int i=0;i<1<<n-m;i++)
            {
                vector<int>vec;
                for(int j=0;j<n-m;j++)
                    vec.push_back(((i>>j)&1)+1);
                if(solve(vec))
                {
                    flag=0;
                    cout<<"Yes\n";
                    for(int x:vec)
                        cout<<x<<" ";
                    cout<<"\n";
                    break;
                }
            }
            if(flag)
                cout<<"No\n";
            continue;
        }
        if(7<=cid&&cid<=11)
        {
            for(int i=1;i<=n;i++)
                vis[i]=vis1[i]=0,
                s[i]=s[i-1]^a[i];
            for(int i=1;i<=n;i++)
                for(int j=1;j<=m;j++)
                    f[i][j]=0;
            f[0][0]=1;
            for(int i=1;i<=n;i++)
            {
                f[i][i]|=f[i-1][i-1]&(i<=m&&a[i]==b[i]);
                for(int j=4;j<=i;j+=3)
                    for(int k=1;k<=m;k++)
                        f[i][k]|=f[i-j][k-1]&((s[i]^s[i-j])==b[k]);
            }
            if(f[n][m])
            {
                cout<<"Yes\n";
                int u=n,cnt=0;
                for(int i=m;i>=1;i--)
                {
                    if(u==i&&f[i-1][i-1]&&a[i]==b[i])
                    {
                        --u;
                        continue;
                    }
                    int now=a[u];
                    for(int j=4;j<=u;j+=3)
                    {
                        now^=a[u-j+1];
                        if(f[u-j][i-1]&&(s[u]^s[u-j])==b[i])
                        {
                            u-=j;
                            int x=0,y=j;
                            while(x!=2||y!=0)
                            {
                                for(int p=0;p<x/2;p++)
                                    cout<<1<<" ";
                                y+=x/2;
                                x&=1;
                                for(int p=0;p<y/2;p++)
                                    cout<<2<<" ";
                                x+=y/2;
                                y&=1;
                            }
                            ++cnt;
                            break;
                        }
                    }
                }
                for(int i=0;i<cnt;i++)
                    cout<<1<<" ";
                cout<<"\n";
            }
            else
                cout<<"No\n";
            continue;
        }
    }
}