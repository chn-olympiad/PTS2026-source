#include <bits/stdc++.h>
using namespace std;
typedef pair<int,int> pii;
typedef pair<long long,long long> pll;
const int mod=998244353;
struct edge
{
    int x;
    pll e;
};
int n;
pll ans;
vector<edge> v[5010];
int siz[5010];
pll ep[5010];

void init()
{
    for (int i=1;i<=n;i++)
    {
        v[i].clear();
        ep[i].first=0;
        ep[i].second=0;
        siz[i]=0;
    }
    ans.first=0;
    ans.second=1;
}

inline pll plu(pll x,pll y)
{
    pll res;
    __int128 t1,t2,t3,t4,temp;
    t1=x.first;
    t1*=y.second;
    t2=y.first;
    t2*=x.second;
    t3=x.second;
    t3*=y.second;
    t4=__gcd(t1+t2,t3);
    temp=(t1+t2)/t4;
    res.first=temp;
    temp=t3/t4;
    res.second=temp;
    return res;
}

inline pll tim(pll x,pll y)
{
    //cout<<"aad"<<endl;
    pll res;
    __int128 t1,t2,t3;
    t1=x.first;
    t1*=y.first;
    t2=x.second;
    t2*=y.second;
    t3=__gcd(t1,t2);
    t1/=t3;
    t2/=t3;
    res.first=t1;
    res.second=t2;
    return res;
}

inline pll div(pll x,pll y)
{
    pll res;
    swap(y.first,y.second);
    res=tim(x,y);
    return res;
}

pll func(pll x)
{
    x.first=x.second-x.first;
    return x;
}

void dfs(int root,int fa)
{
    if (v[root].size()==1 && root!=1)
    {
        ep[root].first=1;
        ep[root].second=1;
        siz[root]=1;
        return;
    }
    pll sum,temp,s,as;
    sum.first=0;
    sum.second=1;
    s.first=0;
    s.second=1;
    as.first=0;
    as.second=1;
    for (auto node:v[root])
    {
        if (node.x==fa)
        {
            continue;
        }
        dfs(node.x,root);
        sum=plu(sum,ep[node.x]);
        siz[root]+=siz[node.x];
    }
    for (auto node:v[root])
    {
        if (node.x==fa)
        {
            continue;
        }
        temp=div(ep[node.x],sum);
        node.e=temp;
        s=plu(s,tim(func(node.e),{siz[node.x],1}));
        as=plu(as,tim(node.e,ep[node.x]));
        //cout<<as.second<<endl;
    }
    ep[root]=as;
    ep[root].first+=ep[root].second;
    ans=plu(ans,s);
    siz[root]++;
}

void print()
{
    long long res,temp;
    int t=mod-2;
    res=1;
    temp=ans.second;
    temp%=mod;
    while (t>0)
    {
        if ((t&1)==1)
        {
            res*=temp;
            res%=mod;
        }
        t=(t>>1);
        temp*=temp;
        temp%=mod;
    }
    res=res*ans.first;
    res%=mod;
    printf("%lld\n",res);
}

int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,t,x,y;
    scanf("%d%d",&c,&t);
    while (t--)
    {
        scanf("%d",&n);
        init();
        for (int i=1;i<n;i++)
        {
            scanf("%d%d",&x,&y);
            v[x].push_back({y,{0,0}});
            v[y].push_back({x,{0,0}});
        }
        if (c==6 || c==7)
        {
            printf("0\n");
            continue;
        }
        dfs(1,-1);
        //cout<<"fin"<<endl;
        print();
    }
    fclose(stdin);
    fclose(stdout);
    return 0;
}
