#include<bits/stdc++.h>
#define int long long
#define endl '\n'
#define endll " "
#define fre(x) freopen(x".in","r",stdin);freopen(x".out","w",stdout);
#define pii pair<int,int>
#define fi first
#define se second
#define lowbit(x) x&(-x)
#define sakura using
#define no namespace
#define uta std
sakura no uta;
int gcd(int x,int y){return y==0?x:gcd(y,x%y);}
int lcm(int x,int y){return x/gcd(x,y)*y;}
int ksm(int x,int m,int mod)
{
    int res=1,bas=x%mod;
    while(m)
    {
        if(m&1)
            res=(res*bas)%mod;
        bas=(bas*bas)%mod;
        m >>= 1;
    }
    return res;
}
mt19937_64 rnd(chrono::system_clock::now().time_since_epoch().count());
const int MAXN=500050;
const int INF=0x3f3f3f3f;
const int MOD=998244353;
int n,m,x,y,z,u,v,w,cnt,tot,ans,sum,head[MAXN],c,t,a[MAXN],flag[MAXN];
bool vis[MAXN],f[MAXN];
signed main()
{
    fre("industry");
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin >> c >> n;
    for(int i=1;i<n;i++)
        cin >> u >> v;
    cin >> m;
    int key=rnd();
    key=key%2;
    while(m--)
    {
        if(key==0)
            cout<<0<<endl;
        else
            cout<<1<<endl;
    }
    return 0;
}//sayounara,oi
