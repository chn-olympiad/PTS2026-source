#include<bits/stdc++.h>
#define fi first
#define se second
#define pb push_back
#define fr(i,a,b) for(int i=a;i<=b;++i)
#define fd(i,a,b) for(int i=a;i>=b;--i)
using namespace std;
using ll=long long;
using ull=unsigned ll;
using ld=long double;
using pii=pair<int,int>;
template<typename T>
void ckmax(T &x,T y){x=x>y?x:y;}
template<typename T>
void ckmin(T &x,T y){x=x<y?x:y;}
constexpr int N=250;
int C,T,n,m;
int a[N+5];
int b[N+5];
namespace sub1
{
    int c[3*N+5];
    int op[N+5];
    bool flg;
    void dfs(int l,int r)
    {
        if(flg) return;
        if(r-l+1==m)
        {
            fr(i,l,r) if(c[i]!=b[i-l+1]) return;
            flg=1;
            puts("Yes");
            fr(i,1,n-m) printf("%d ",op[i]);
            puts("");
            return;
        }
        int x=c[l],y=c[l+1];
        c[r+1]=x^y;
        op[n-r+l]=1;
        dfs(l+2,r+1);
        c[l]=x,c[l+1]=y;
        x=c[r],y=c[r-1];
        c[l-1]=x^y;
        op[n-r+l]=2;
        dfs(l-1,r-2);
        c[r]=x,c[r-1]=y;
    }
    void solve()
    {
        flg=0;
        fr(i,1,n) c[N+i]=a[i];
        dfs(N+1,N+n);
        if(!flg) puts("No");
    }
}
namespace sub2
{
    void solve()
    {
        int val=0;
        fr(i,1,n) val^=a[i];
        if(val!=b[1]) puts("No");
        else
        {
            puts("Yes");
            fr(i,1,n-m) printf("1 ");
            puts("");
        }
    }
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%d%d",&C,&T);
    while(T--)
    {
        scanf("%d%d",&n,&m);
        fr(i,1,n) scanf("%d",&a[i]);
        fr(i,1,m) scanf("%d",&b[i]);
        int val=0;
        fr(i,1,n) val^=a[i];
        fr(i,1,m) val^=b[i];
        if(val) {puts("No");continue;}
        if(n<=16) sub1::solve();
        else if(m==1) sub2::solve();
        else sub1::solve();
    }
    return 0;
}