#include<bits/stdc++.h>
#include "starmap.h"
#define int long long
#define endl '\n'
#define endll " "
#define fre(x) freopen(x".in","r",stdin);freopen(x".out","w",stdout);
#define pii pair<int,int>
#define fi first
#define se second
#define pb push_back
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
int n,m,z,w,cnt,tot,sum,head[MAXN];
bool vis[MAXN];
struct node
{
    int val,id;
}in[MAXN];
struct edge
{
    int to,nxt;
}e[MAXN];
bool cmp(node x,node y)
{
    return x.val<y.val;
}
void add_edge(int u,int v)
{
    e[++tot].to=v;
    e[tot].nxt=head[u];
    head[u]=tot;
}
void init(int c,int t)
{
    return;
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
    int len=u.size(),cnt=p,sum=1,ans[501][501],tool,cs=0;
    memset(ans,0,sizeof(ans));
    for(int i=0;i<len;i++)
    {
        add_edge(u[i],v[i]);
        add_edge(v[i],u[i]);
        in[u[i]].val++;
        in[v[i]].val++;
        in[u[i]].id=u[i];
        in[v[i]].id=v[i];
    }
    sort(in+1,in+n+1,cmp);
    while(cnt)
    {
        bool flag2=0;
        vector<int> h;
        sort(in+1,in+n+1,cmp);
        for(int i=head[in[1].id];i;i=e[i].nxt)
            h.pb(e[i].to);
        ans[p-cnt+1][sum]=in[1].id;
        for(int i=2;i<=n;i++)
        {
            bool flag=0;
            for(int j=0;j<h.size();j++)
                if(in[i].id==h[j])
                {
                    flag=1;
                    break;
                }
            if(!flag)
            {
                in[1].val++;
                in[i].val++;
                add_edge(in[1].id,in[i].id);
                add_edge(in[i].id,in[1].id);
                sum++;
                ans[p-cnt+1][sum]=in[i].id;
            }
            if(sum==k)
            {
                cnt--;
                sum=1;
                flag2=1;
                break;
            }
        }
        if(flag2)
            continue;
        if(k%2==1)
            tool=k/2+1;
        else
            tool=k/2;
        if(sum>=tool)
        {
            for(int i=1;i<=tool;i++)
            {
                in[h[i-1]].val++;
                in[1].val++;
                add_edge(in[1].id,in[h[i-1]].id);
                add_edge(in[h[i-1]].id,in[1].id);
            }
            cs++;
            cnt--;
            sum=1;
        }
    }
    report(tot/2-cs);
    for(int i=1;i<=p-cnt+1;i++)
    {
        vector<int> s(k);
        for(int j=1;j<=k;j++)
            s.pb(ans[i][j]);
        invert(s);
    }
}//shiroiyukigamachini,yasashigutsudakuyomori.White Album 2 ~coda~
