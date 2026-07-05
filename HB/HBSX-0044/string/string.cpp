#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N=200,mod=998244353;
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
int str[N];
signed main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c=read(),t=read();
    while (t--)
    {
        int n=read(),k=read();
        char ch=getchar();
        while (!isdigit(ch)) ch=getchar();
        for (int i=1;i<n;i++) str[i]=ch^48,ch=getchar();
        str[n]=ch^48;

        if (c>=4 && c<=6)
        {
            if (n==1 || (k-(n+1)*n/2+1)%(n-1)!=0)
            {
                cout<<"Impossible\n";
                continue;
            }
            for (int i=1;i<=n+(k-(n+1)*n/2+1)/(n-1);i++) cout<<0;
            cout<<"\n";
        }
        else
        {
			for (int i=1;i<=n;i++) cout<<str[i];
			cout<<"\n";
		}
    }
}
