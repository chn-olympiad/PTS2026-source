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
constexpr int N=200,K=3000,INF=1e9;
int C,T,n,k;
char s[N+5];
namespace sub1
{
    int a[20];
    int mn;
    int ans[20];
    void dfs(int x)
    {
        if(x>=mn) return;
        bool flg=0;
        int cnt=0;
        fr(l,1,x)
        {
            int sta=0;
            fr(r,l,x)
            {
                if(sta==0)
                {
                    if(r-l+1>n) sta=1;
                    else if(s[r-l+1]-'0'<a[r]) sta=1;
                    else if(s[r-l+1]-'0'>a[r]) sta=-1;
                }
                if(r-l+1==n&&sta==0) flg=1;
                if(sta==-1||(sta==0&&r-l+1<n)) ++cnt;
            }
        }
        if(cnt==k&&flg)
        {
            mn=x;
            fr(i,1,x) ans[i]=a[i];
            return;
        }
        if(x>=15) return;
        a[x+1]=0;
        dfs(x+1);
        a[x+1]=1;
        dfs(x+1);
    }
    void solve()
    {
        mn=1e9;
        dfs(0);
        if(mn==1e9) puts("Impossible");
        else
        {
            fr(i,1,mn) printf("%d",ans[i]);
            puts("");
        }
    }
}
namespace subB
{
    constexpr int N=50,K=2000;
    int f[K+5][N+5];
    int ans[2*K+5];
    void solve()
    {
        k-=n*(n+1)/2-1;
        if(k<0||n==1) return puts("Impossible"),void();
        fr(i,0,k) fr(j,1,n-1) f[i][j]=INF;
        f[0][n-1]=0;
        fr(i,0,k-1)
        {
            fd(j,n-1,1)
            {
                if(i+j<=k) ckmin(f[i+j][min(n-1,j+1)],f[i][j]+1);
                ckmin(f[i][1],f[i][j]+1);
            }
        }
        int x=k,y=n-1,tot=0;
        fr(i,1,n-1) if(f[k][i]<f[k][y]) y=i;
        while(x)
        {
            if(y==1)
            {
                fr(ny,2,n-1)
                {
                    if(f[x][1]==f[x][ny]+1)
                    {
                        y=ny;
                        ans[++tot]=1;
                        break;
                    }
                }
                if(y!=1) continue;
            }
            if(y==n-1&&x>=y&&f[x][y]==f[x-y][y]+1)
            {
                x=x-y;
                ans[++tot]=0;
                continue;
            }
            if(x>=y-1&&f[x][y]==f[x-y+1][y-1]+1)
            {
                x-=y-1;
                --y;
                ans[++tot]=0;
                continue;
            }
            assert(0);
        }
        fr(j,1,n) printf("0");
        fd(j,tot,1) printf("%d",ans[j]);
        puts("");
    }
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%d%d",&C,&T);
    while(T--)
    {
        scanf("%d%d%s",&n,&k,s+1);
        bool flgB=1;
        if(n>50||k>2000) flgB=0;
        fr(i,1,n) if(s[i]=='1') flgB=0;
        if(flgB) subB::solve();
        else sub1::solve();
    }
    return 0;
}