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
ll n,m;
ll a[305],b[305];
ll tmp[305];
void solv()
{
    ll x=n-m;
    for(int S=0;S<(1<<x);S++)
    {
        for(int i=n+1;i<=2*n;i++)tmp[i]=a[i-n];
        ll l=n+1,r=2*n;
        for(int i=0;i<x;i++)
        {
            ll op=(S>>i)&1;
            if(op==0)
            {
                r++,tmp[r]=tmp[l]^tmp[l+1],l+=2;
            }
            if(op==1)
            {
                l--,tmp[l]=tmp[r]^tmp[r-1],r-=2;
            }
        }
        bool flg=1;
        for(int i=l,p=1;i<=r;i++,p++)
        {
            if(b[p]!=tmp[i])flg=0;
        }
        if(flg)
        {
            cout<<"Yes\n";
            for(int i=0;i<x;i++)
            {
                ll op=(S>>i)&1;
                cout<<op+1<<' ';
            }
            cout<<'\n';
            return;
        }
    }
    cout<<"No\n";
}
void solv1()
{
    ll rs=0;
    for(int i=1;i<=n;i++)rs^=a[i];
    if(rs!=b[1])
    {
        cout<<"No\n";
        return;
    }
    cout<<"Yes\n";
    for(int i=1;i<n;i++)cout<<1<<' ';
    cout<<'\n';
}
void solve()
{
    n=read(),m=read();
    for(int i=1;i<=n;i++)a[i]=read();
    for(int i=1;i<=m;i++)b[i]=read();
    if(n<=16&&m<=16){solv();return;}
    if(m==1){solv1();return;}
    return;
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    clock_t start=clock();
    ll c=read(),t=read();
    while(t--)solve();
    clock_t end=clock();
    // cerr<<(end-start)*1.00/CLOCKS_PER_SEC<<'\n';
    return c-c;
}