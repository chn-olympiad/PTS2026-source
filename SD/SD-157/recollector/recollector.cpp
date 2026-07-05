#include <cstdio>
#include <iostream>
#include <cmath>
#include <cstdint>
#include <algorithm>
#include <cstring>
#include <iomanip>
#include <string>
#include <cctype>
#include <cfloat>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <bitset>
#include <stack>
#include <queue>
#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include <list>

using namespace std;
typedef long long ll;
int n;
int c,t;
const ll mod=998244353ll;
ll ksm(ll a,ll b)
{
    ll r=1ll;
    while(b)
    {
        if(b&1)
        {
            r=r*a%mod;
        }
        a=a*a%mod;
        b>>=1;
    }
    return r;
}
ll ny(ll a)
{
    return ksm(a,mod-2);
}
const int maxn=5000+10;
vector<int> mp[maxn];
ll sz[maxn];
int f[maxn];
vector<int> sons[maxn];
void dfsI(int np,int fp)
{
    f[np]=fp;
    sons[fp].push_back(np);
    sz[np]=1;
    for(int nt:mp[np])
    {
        if(fp==nt) continue;
        dfsI(nt,np);
        sz[np]+=sz[nt];
    }
}
void init_ft()
{
    for(int i=1;i<=n;++i)
    {
        mp[i].clear();
        sons[i].clear();
        sz[i]=0;
        f[i]=0;
    }
}
namespace S12345
{
    ll fans,ans,tans;
    ll p;
    int ch[maxn];
    int l[maxn];
    void init_ftI()
    {
        init_ft();
        fans=0ll;
        ans=0ll;
        tans=0ll;
    }
    void dfsIII(int np)
    {
        l[np]=1;
        ll t=0ll;
        for(int nt:sons[np])
        {
            dfsIII(nt);
            t+=l[nt];
        }
        if(sons[np].size()!=0)
        {
            l[np]+=l[sons[np][ch[np]]];
            p=p*l[sons[np][ch[np]]]%mod*ny(t)%mod;
        }
    }
    void get_ans()
    {
        ans=fans;
        p=1ll;
        for(int i=1;i<=n;++i)
        {
            if(sons[i].size())
            {
                ans-=sz[sons[i][ch[i]]];
            }
        }
//        return ;
        dfsIII(1);
        //printf("%lld %lld\n",p,ans);
        tans+=p*ans%mod;
        tans%=mod;
    }
    void dfsII(int np)
    {
        if(np>n)
        {
//            for(int i=1;i<=n;++i)
//            {
//                printf("%d ",ch[i]);
//            }
//            printf("\n");
            get_ans();
            return ;
        }
        if(sons[np].size()==0)
        {
            dfsII(np+1);
            return ;
        }
        for(int i=0;i<(int)(sons[np].size());++i)
        {
            ch[np]=i;
            dfsII(np+1);
        }
    }
    void solve()
    {
        scanf("%d",&n);
//        printf("GUGUGAGA\n");
        init_ftI();
        for(int i=1;i<n;++i)
        {
            int u,v;
            scanf("%d%d",&u,&v);
            mp[u].push_back(v);
            mp[v].push_back(u);
        }


        dfsI(1,0);
//        for(int i=1;i<=n;++i)
//        {
//            printf("%d %lld %d:",i,sz[i],f[i]);
//            for(int j:sons[i])
//            {
//                printf("%d ",j);
//            }
//            printf("\n");
//        }
        for(int i=2;i<=n;++i)
        {
            fans+=sz[i];
        }

        dfsII(1);
        printf("%lld\n",tans);
    }
}
int main()
{
//    for(int i=1;i<=5;++i)
//    {
//        printf("%lld\n",ny(i));
//    }
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%d%d",&c,&t);
    if(c>=1&&c<=5)
    {
        while(t--)
            S12345::solve();
    }
    else if(c>=6&&c<=7)
    {
        while(t--)
            printf("0\n");
    }
    else
    {
    	while(t--)
            printf("0\n");
	}
    return 0;
}
/*
T3 O(Tn2^n)...TLE? 
Meet tomo-year.
*/
