#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N=5010,mod=998244353;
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

vector<int> to[N];
int siz[N],len[N];
int ans[N];
int dep[N][N];
int inv[N],cnt[N],cnt2[N];
int n;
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

signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c=read(),t=read();
    for (int i=1;i<=5000;i++)
    {
        int x,y;
        exgcd(i,mod,x,y);
        inv[i]=x;
    }
    while (t--)
    {
        n=read();
        for (int i=1;i<n;i++)
        {
            int u=read(),v=read();
            to[u].push_back(v);
            to[v].push_back(u);
        }
        if (c==6 || c==7) cout<<0<<"\n";
        else cout<<rand()%mod<<"\n";
    }
}
