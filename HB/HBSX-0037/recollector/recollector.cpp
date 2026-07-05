#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353;
const int mx=5100;
int n;
int fread()
{
    int xxx=0,www=1;char chhh=getchar();
    while(chhh<'0'||chhh>'9') www=chhh=='-'?-1:1,chhh=getchar();
    while(chhh>='0'&&chhh<='9') xxx=xxx*10+(chhh-'0'),chhh=getchar();
    return xxx*www;
}
struct edge
{
    int to,nxt,fz,fm;
}e[mx*2];
int h[mx],cnt;
int fa[mx],siz[mx];
struct jd
{
    int fz,fm;
}aa[mx];
void build(int u,int v)
{
    e[++cnt].to=v;
    e[cnt].nxt=h[u];
    h[u]=cnt;
}
int ksm(int xx,int yy)
{
    int zz=1;
    while(yy)
    {
        if(yy%2) zz*=xx;
        xx*=xx;
        yy/=2;
        xx%=mod;
        zz%=mod;
        // cout<<zz<<endl;
    }
    return zz;
}
int inv(int xxxx)
{
    return ksm(xxxx,mod-2)%mod;
}
int gcd(int xx,int yy)
{
    if(xx%yy==0) return yy;
    return gcd(yy,xx%yy);
}
void getfa(int u,int f)
{
    fa[u]=f;
    for(int i=h[u];i;i=e[i].nxt)
    {
        int v=e[i].to;
        if(v==f) continue;
        getfa(v,u);
        siz[u]+=siz[v];
    }
    siz[u]++;
}
int ans=0;
void solve(int u)
{
    aa[u].fm=1;
    aa[u].fz=0;
    int up=0,down=1;
    for(int i=h[u];i;i=e[i].nxt)
    {
        int v=e[i].to;
        if(v==fa[u]) continue;
        solve(v);
        int g=gcd(down,aa[v].fm);
        up=up*(aa[v].fm/g)+aa[v].fz*(down/g);
        down/=g;
        down*=aa[v].fm;
    }
    // cout<<"?? "<<u<<' '<<up<<' '<<down<<endl;
    for(int i=h[u];i;i=e[i].nxt)
    {
        int v=e[i].to;
        if(v==fa[u]) continue;
        e[i].fm=up*aa[v].fm;
        e[i].fz=down*aa[v].fz;
        // cout<<v<<' '<<e[i].fz<<' '<<e[i].fm<<endl;
        // cout<<"?\n";
        int g=gcd(e[i].fz,e[i].fm);
        // cout<<g<<endl;
        e[i].fz/=g;
        e[i].fm/=g;
        int ffz=aa[v].fz*e[i].fz;
        int ffm=aa[v].fm*e[i].fm;
        g=gcd(ffz,ffm);
        // cout<<g<<endl;
        ffz/=g,ffm/=g;
        g=gcd(ffm,aa[v].fm);
        // cout<<g<<endl;
        aa[u].fz=(aa[u].fz*ffm/g)+ffz*aa[u].fm/g;
        aa[u].fm=(aa[u].fm/g*ffm);
        // aa[u].fz+=(aa[v].fz*e[i].fz),aa[u].fm+=(aa[v].fm*e[i].fm);
        g=gcd(aa[u].fm,aa[u].fz);
        aa[u].fm/=g,aa[u].fz/=g;
        e[i].fz=e[i].fm-e[i].fz;
        // ans+=((e[i].fz*siz[v])%mod)*inv(e[i].fm)%mod;
    }
    aa[u].fz+=aa[u].fm;
}
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    // cout<<inv(3)%mod*7%mod;
    int c=fread(),T=fread();
    while(T--)
    {
        n=fread();
        cnt=0;
        memset(h,0,sizeof(h));
        memset(e,0,sizeof(e));
        memset(fa,0,sizeof(fa));
        memset(siz,0,sizeof(siz));
        memset(aa,0,sizeof(aa));
        for(int i=1;i<n;i++) 
        {
            int u=fread(),v=fread();
            build(u,v),build(v,u);
        }
        getfa(1,0);
        // for(int i=1;i<=n;i++)
        // {
        //     cout<<fa[i]<<' '<<siz[i]<<endl;
        // }
        solve(1);
        // for(int i=1;i<=n;i++)
        // {
        //     cout<<i<<' '<<aa[i].fz<<' '<<aa[i].fm<<endl;
        // }
        // cout<<"DEBUG\n";
        // for(int i=1;i<=cnt;i++)
        // {
        //     if(e[i].fz)
        //     {
        //         // cout<<e[i].to<<' '<<siz[e[i].to]<<' '<<e[i].fz<<' '<<e[i].fm<<endl;
        //         ans+=(siz[e[i].to]*e[i].fz)%mod*inv(e[i].fm)%mod;
        //         ans%=mod;
        //     }
        // }
        cout<<ans<<endl;
        // cout<<117*inv(20)%mod<<endl;
        // cout<<inv(686293*0*25)<<endl;
        ans=0;
    }
    return 0;
}
/*
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/