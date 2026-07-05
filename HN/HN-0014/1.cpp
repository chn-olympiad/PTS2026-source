#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353;
int ksm(int a,int b)
{
    int ans=1;
    while(b)
    {
        if(b&1) ans=ans*a%mod;
        a=a*a%mod,b>>=1;
    }
    return ans;
}
int f[1<<22],g[1<<22],tr[1<<22];
void NTT(int f[],int len,bool flag)
{
    for(int i=0;i<len;i++) if(i<tr[i]) swap(f[i],f[tr[i]]);
    for(int i=2;i<=len;i<<=1)
    {
        int w=ksm(3,(mod-1)/i);
        if(flag) w=ksm(w,mod-2);
        for(int j=0;j<len;j+=i)
            for(int k=j,now=1;k<j+i/2;k++,now=now*w%mod)
            {
                int tmp=f[k+i/2]*now%mod;
                f[k+i/2]=(f[k]-tmp+mod)%mod;
                f[k]=(f[k]+tmp)%mod;
            }
    }
    if(flag)
    {
        int inv=ksm(len,mod-2);
        for(int i=0;i<len;i++) f[i]=f[i]*inv%mod;
    }
}
signed main()
{
    freopen("1.in","r",stdin);
    freopen("1.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int n,m;
    cin>>n>>m;
    for(int i=0;i<=n;i++) cin>>f[i];
    for(int i=0;i<=m;i++) cin>>g[i];
    int len=1;
    while(len<=n+m) len<<=1;
    for(int i=0;i<len;i++) tr[i]=(tr[i>>1]>>1)|((i&1)?(len>>1):0);
    NTT(f,len,0),NTT(g,len,0);
    for(int i=0;i<len;i++) f[i]=f[i]*g[i]%mod;
    NTT(f,len,1);
    for(int i=0;i<=n+m;i++) cout<<f[i]<<' ';
    return 0;
}