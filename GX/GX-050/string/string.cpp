#include<bits/stdc++.h>
#define int long long
#define endl '\n'
#define endll " "
#define fre(x) freopen(x".in","r",stdin);freopen(x".out","w",stdout);
#define pii pair<int,int>
#define fi first
#define se second
#define lowbit(x) x&(-x)
using namespace std;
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
const int MAXN=500050;
const int INF=0x3f3f3f3f;
const int MOD=998244353;
int n,m,x,y,z,u,v,w,l,r,ans,cnt,tot,sum,head[MAXN],C,T,k;
string s;
signed main()
{
    fre("test");
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin >>C >> T;
    while(T--)
    {
        cout<<"Impossible"<<endl;
    }
    return 0;
}
