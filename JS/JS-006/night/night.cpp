#include <bits/stdc++.h>
#define rep(i,n) for(int i=0,del##i##verme=int(n);i<del##i##verme;++i)
#define rep1(i,n) for(int i=1,parano##i##a=int(n);i<=parano##i##a;++i)
#define per(i,n) for(int i=int(n)-1;i>=0;--i)
#define per1(i,n) for(int i=int(n);i>=1;--i)
#define pb push_back
#define mp make_pair
#define fi first
#define se second
#define y0 LingLuo
#define y1 VividCycle
typedef long long ll;
typedef unsigned long long ull;
typedef long double ldb;
const ll mod1=998244353;
const ll mod2=1000000007;
using namespace std;
bool ok[255][255][255];
void init()
{
    ok[2][0][1]=true;
    for(int n=2;n<=250;++n)
    {
        rep(j,n) rep(k,n) if(ok[n][j][k])
        {
            ok[n+1][(j==n-1)?0:(j+2)][(k==n-1)?0:(k+2)]=true;
            ok[n+1][(j==0)?(n-1):(j-1)][(k==0)?(n-1):(k-1)]=true;
        }
    }
}
int ctest,t,n,m;
int a[255],b[255],c[255],p[255],q[255];
vector<int> ans;
int rest;
void Recover(int N,int P,int Q)
{
  //  cout<<N<<P<<Q<<endl;
    if(N==2) return ;
    if(P!=1&&Q!=1&&ok[N-1][(P==0)?(N-2):(P-2)][(Q==0)?(N-2):(Q-2)])
    {
        ans.pb(1);Recover(N-1,(P==0)?(N-2):(P-2),(Q==0)?(N-2):(Q-2));return ;
    }
    ans.pb(2);Recover(N-1,(P==N-2)?0:(P+1),(Q==N-2)?0:(Q+1));
}
bool check(int L,int R,int x)
{
    if(R-L+1==m)
    {
        for(int i=L;i<=R;++i) if(c[i]!=b[i-L+1]) return false;
        rest=x;return true;
    }
    int y=c[R+1];c[R+1]=c[L]^c[L+1];if(check(L+2,R+1,x<<1))return true;c[R+1]=y;
    int z=c[L-1];c[L-1]=c[R]^c[R-1];if(check(L-1,R-2,x<<1|1))return true;c[L-1]=z;
    return false;
}
void Q()
{
    cin>>n>>m;ans.clear();
    rep1(i,n)
    {
        cin>>a[i];p[i]=p[i-1]^a[i];
    }
    rep1(i,m)
    {
        cin>>b[i];q[i]=q[i-1]^b[i];
    }
    if(p[n]!=q[m])
    {
        cout<<"No\n";return ;
    }
    if(n==m)
    {
        rep1(i,n) if(a[i]!=b[i])
        {
            cout<<"No\n";return ;
        }
        cout<<"Yes\n\n";return ;
    }
    if(m==1)
    {
        cout<<"Yes\n";
        rep1(i,n-1) cout<<'1'<<" \n"[i==n-1];
        return ;
    }
    if(m==2)
    {
        rep(i,n) rep(j,n) if(ok[n][i][j]&&(p[i]^p[j]^p[n*(i>j)])==b[1])
        {
            cout<<"Yes\n";
        //    cout<<i<<" / "<<j<<endl;
            Recover(n,i,j);
            rep1(k,n-m) cout<<ans[k-1]<<" \n"[k==n-m];
            return ;
        }
        cout<<"No\n";return ;
    }
    if(n<=16)
    {
        rest=-1;
        rep1(i,n) c[100+i]=a[i];
        if(!check(100+1,100+n,0))
        {
            cout<<"No\n";return ;
        }
        else
        {
            cout<<"Yes\n";
            per(i,n-m) cout<<"12"[(rest>>i)&1]<<" \n"[i==0];
            return ;
        }
    }
}
int main()
{
    #ifndef DEBUG
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    #endif
    ios_base::sync_with_stdio(false);cin.tie(0);init();
    cin>>ctest>>t;while(t--)Q();
    return 0;
}
// miandui xiongxiande jinhou bie likai wo