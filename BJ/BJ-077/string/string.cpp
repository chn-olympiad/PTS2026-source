#include<iostream>
#include<cstdio>
#include<algorithm>
#include<cassert>
#include<vector>
#include<set>
#include<bitset>
#include<ctime>
using namespace std;
typedef long long ll;
typedef pair<ll,ll> pll;
inline ll read()
{
    ll x=0,f=1;
    char ch=getchar();
    while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
    while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
    return x*f;
}
inline char getc()
{
    char ch=getchar();
    while(ch!='0'&&ch!='1')ch=getchar();
    return ch;
}
ll n,k,len,rm;
ll a[205];
bitset<3005> f[4005][205][2];
ll nx[205][3],rs[205][3],rc[205][3];
ll b[205];
ll ans[5005];
void solve()
{
    n=read(),k=read();
    for(int i=1;i<=n;i++)a[i]=getc()-'0';
    if(n==1&&a[1]==0)
    {
        cout<<"Impossible\n";
        return;
    }
    a[n+1]=-1;
    for(int i=0;i<=n;i++)
    {
        for(int op=0;op<=2;op++)
        {
            for(int p=1;p<=i;p++)b[p]=a[p];
            b[i+1]=op;
            nx[i][op]=0;
            ll sum=0,cnt=0;
            for(int j=1;j<=i+1;j++)
            {
                bool flg=1;
                ll pres=sum;
                for(int p=j;p<=i+1;p++)
                {
                    ll x=b[p],y=a[p-j+1];
                    if(x==y&&p-j+1!=n)sum++;
                    if(x<y)
                    {
                        flg=0;
                        sum+=(i+1-p+1),cnt++;
                        break;
                    }
                    if(x>y){flg=0;break;}
                }
                if(flg){nx[i][op]=(i+1-j+1),sum=pres;break;}
            }
            rs[i][op]=sum,rc[i][op]=cnt;
        }
    }
    len=n+max(n+n,k/(max(1ll,n-1))*2);
    for(int m=n;m<=len;m++)
    {
        for(int p=0;p<=n;p++)f[0][p][0].reset(),f[0][p][1].reset();
        f[0][0][0]=1;
        for(int i=0;i<m;i++)
        {
            // for(int p=0;p<=n;p++)g[p][0]=f[p][0],g[p][1]=f[p][1],f[p][0].reset(),f[p][1].reset();
            for(int p=0;p<=n;p++)f[i+1][p][0].reset(),f[i+1][p][1].reset();
            for(int p=0;p<=n;p++)
            {
                ll nxt=nx[p][0],y=(m-i-1)*rc[p][0]+rs[p][0],ok=(nxt==n);
                f[i+1][nxt][ok]|=(f[i][p][0]<<y),f[i+1][nxt][1]|=(f[i][p][1]<<y);
                nxt=nx[p][1],y=(m-i-1)*rc[p][1]+rs[p][1],ok=(nxt==n);
                f[i+1][nxt][ok]|=(f[i][p][0]<<y),f[i+1][nxt][1]|=(f[i][p][1]<<y);
            }
        }
        for(int i=m;i<=m;i++)
        {
            // for(int p=0;p<=n;p++)g[p][0]=f[p][0],g[p][1]=f[p][1],f[p][0].reset(),f[p][1].reset();
            for(int p=0;p<=n;p++)f[i+1][p][0].reset(),f[i+1][p][1].reset();
            for(int p=0;p<=n;p++)
            {
                ll nxt=nx[p][2],y=(m-i-1)*rc[p][2]+rs[p][2],ok=(nxt==n);
                f[i+1][nxt][ok]|=(f[i][p][0]<<y),f[i+1][nxt][1]|=(f[i][p][1]<<y);
            }
        }
        if(!f[m+1][0][1][k])continue;
        ll pp=0,po=1,pk=k,flg=0;
        for(int i=m;i>=m;i--)
        {
            for(int p=0;p<=n;p++)
            {
                ll nxt=nx[p][2],y=(m-i-1)*rc[p][2]+rs[p][2],ok=(nxt==n);
                if(nxt==pp&&ok==po&&pk>=y&&f[i][p][0][pk-y])
                {
                    flg=1,pp=p,po=0,pk-=y,ans[i+1]=2;
                    break;
                }
                if(nxt==pp&&1==po&&pk>=y&&f[i][p][1][pk-y])
                {
                    flg=1,pp=p,po=1,pk-=y,ans[i+1]=2;
                    break;
                }
            }
        }
        for(int i=m-1;i>=0;i--)
        {
            for(int p=0;p<=n;p++)
            {
                ll nxt=nx[p][1],y=(m-i-1)*rc[p][1]+rs[p][1],ok=(nxt==n);
                if(nxt==pp&&ok==po&&pk>=y&&f[i][p][0][pk-y])
                {
                    flg=1,pp=p,po=0,pk-=y,ans[i+1]=1;
                    break;
                }
                if(nxt==pp&&1==po&&pk>=y&&f[i][p][1][pk-y])
                {
                    flg=1,pp=p,po=1,pk-=y,ans[i+1]=1;
                    break;
                }
                nxt=nx[p][0],y=(m-i-1)*rc[p][0]+rs[p][0],ok=(nxt==n);
                if(nxt==pp&&ok==po&&pk>=y&&f[i][p][0][pk-y])
                {
                    flg=1,pp=p,po=0,pk-=y,ans[i+1]=0;
                    break;
                }
                if(nxt==pp&&1==po&&pk>=y&&f[i][p][1][pk-y])
                {
                    flg=1,pp=p,po=1,pk-=y,ans[i+1]=0;
                    break;
                }
            }
        }
        for(int i=1;i<=m;i++)cout<<ans[i];
        cout<<'\n';
        // cerr<<m<<'\n';
        return;
    }
    cout<<"Impossible\n";
    return;
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    clock_t start=clock();
    ll c=read(),t=read();
    while(t--)solve();
    clock_t end=clock();
    // cerr<<(end-start)*1.00/CLOCKS_PER_SEC<<'\n';
    return c-c;
}