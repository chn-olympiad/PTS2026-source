#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N=260,mod=998244353;
int read()
{
    char ch=getchar();
    int x=0,f=1;
    while (!isdigit(ch))
    {
        if (ch=='-') f=-f;
        ch=getchar();
    }
    while (isdigit(ch))
    {
        x=(x<<1)+(x<<3)+(ch^48);
        ch=getchar();
    }
    return x*f;
}
int exgcd(int a,int b,int &x,int &y)
{
    if (!b){x=1,y=0;return a;}
    int g=exgcd(b,a%b,y,x);
    y-=a/b*x;
    return g;
}

/*void up(int p,int fa)
{
    if (to[p].size()==1 && p!=1) return ;
    bool flag=0;
    for (auto v:to[p])
    {
        if (v==fa) continue;
        for (int i=1;i<=n;i++)
        {
            if (!dep[v][i]) continue;
            if (!flag) cnt[i]=dep[v][i];
            else
            {
                memset(cnt2,0,sizeof cnt2);
                for (int j=1;j<=n;j++)
                {
                    if (!cnt[j]) continue;
                    int t=dep[v][i]*cnt[j]%mod,tot=i+j;
                    cnt2[i]+=t*inv[tot]%mod*i%mod;
                    cnt2[j]+=t*inv[tot]%mod*j%mod;
                }
                for (int j=1;j<=n;j++) cnt[j]=cnt2[j];
            }
        }
        flag=1;
    }
    for (int i=1;i<=n;i++) dep[p][i]=cnt[i-1];
}*/
int a[N],b[N];
queue<int> op;
signed main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c=read(),t=read();
    while (t--)
    {
        int n=read(),m=read();
        for (int i=1;i<=n;i++) a[i]=read();
        for (int j=1;j<=m;j++) b[j]=read();
        if (c==3)
        {
            int ans=0;
            for (int i=1;i<=n;i++) ans=ans^a[i];
            if (ans==b[1])
            {
                cout<<"Yes\n";
                for (int i=1;i<n;i++) cout<<1<<' ';
                cout<<"\n";
            }
            else cout<<"No\n";
        }
        else{
            int p=n,q=m;
            while (p>3 && q>3)
            {
                int ans=0;
                while (p>3 && ans!=b[q]) ans=ans^a[p],p--;
                q--;
            }
            int ans=0;
            while (p>3) ans=ans^a[p],p--;
            if (ans==0 && q==3)
            {
                cout<<"Yes\n";
                for (int i=1;i<=n-m;i++) cout<<2<<' ';
                cout<<"\n";
            }
            else cout<<"No\n";
        }
    }
}
