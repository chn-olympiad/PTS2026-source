#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll c,t,n,uu,vv;
ll lsum[10010],len[10010],siz[10010],fa[10010];
vector<ll> g[10010],v[10010];
ll zhi[700],cnt[700],vis[10010],tmp=0,tf=0;
ll ansa,ansb,mods=998244353,x,y;
void exgcd(ll a,ll b,ll &x,ll &y)
{
    if(b==0)
    {
        x=1,y=0;
        return;
    }
    exgcd(b,a%b,x,y);
    ll z=x;x=y,y=z-(a/b)*y;
}
void shai()
{
    for(int i=2;i<=5000;i++)
    {
    //    cout<<i<<endl;
        if(vis[i]==false) zhi[++tmp]=i;
    //    cout<<i<<endl;
        for(int j=1;j<=tmp&&i*zhi[j]<=5000;j++)
        {
            vis[i*zhi[j]]=true;
            if(i%zhi[j]==0) break;
        }
    }
}
void dfs(ll x,ll fax)
{
    ll maxx=0;
    siz[x]=1;if(g[x].size()==1) len[x]=1;
    for(int i=0;i<g[x].size();i++)
    {
        ll to=g[x][i];
        if(fax==to) continue;
        dfs(to,x);
        fa[to]=x;v[x].push_back(to);
        siz[x]+=siz[to];
        lsum[x]+=len[to];
        if(maxx<siz[to])
        {
            maxx=siz[to];
            len[x]=len[to]+1;
        }
    }
}
ll maxs;
void print()
{
    for(int i=1;i<=n;i++)
    {
        cout<<fa[i]<<" "<<siz[i]<<" "<<len[i]<<" "<<lsum[i]<<endl;
    }
    cout<<endl;
}
void cmp(ll x)
{
    for(int i=1;i<=tmp&&zhi[i]<=x;i++)
    {
        if(x%zhi[i]==0)
        {
            maxs=max(maxs,ll(i));
            ll tt=0;
            while(x%zhi[i]==0)
            {
                x/=zhi[i];
                tt++;
            }
            cnt[i]=max(cnt[i],tt);
        }
    }
}
ll cmp2(ll a,ll b)
{
    ll anss=1,x=a;
    while(b)
    {
        if(b&1)
        {
            anss=anss*x%mods;
        }
        x=x*x%mods;
        b>>=1;
    }
    return anss;
}
ll cmp3(ll x)
{
    ll anss=1;
    for(int i=1;i<=maxs;i++)
    {
        if(x%zhi[i]==0)
        {
            ll tt=0;
            while(x%zhi[i]==0)
            {
                x/=zhi[i];
                tt++;
            }
        //    cout<<x<<" "<<zhi[i]<<" "<<cnt[i]<<" "<<tt<<endl;
            anss=anss*cmp2(zhi[i],cnt[i]-tt)%mods;
        }
        else if(cnt[i]!=0) anss=anss*cmp2(zhi[i],cnt[i])%mods;
    }
    return anss;
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>c>>t;
    shai();//cout<<tmp<<endl;
    //for(int i=1;i<=tmp;i++) cout<<zhi[i]<<" ";
    while(t--)
    {
        cin>>n;
        maxs=0;
        for(int i=1;i<=tmp;i++) cnt[i]=0;
        for(int i=1;i<=n;i++)
        {
            g[i].clear();
            v[i].clear();
            lsum[i]=0;
        }
        for(int i=1;i<n;i++)
        {
            cin>>uu>>vv;
            g[uu].push_back(vv);
            g[vv].push_back(uu);
        }
        dfs(1,0);
   //     print();
        for(int i=1;i<=n;i++)
        {
            if(lsum[i]==0) continue;
            cmp(lsum[i]);
        }
        ansb=1;ansa=0;
        for(int i=1;i<=tmp;i++)
        {
        //    cout<<zhi[i]<<" "<<cnt[i]<<endl;
            ansb=(ansb*cmp2(zhi[i],cnt[i]))%mods;
        }
    //    cout<<ansb<<endl;
        for(int i=2;i<=n;i++)
        {
            ll a=lsum[fa[i]]-len[i],b=lsum[fa[i]];
            a=a*siz[i]%mods;
            ll aa=a*cmp3(b)%mods;
    //        cout<<"*"<<a<<" "<<aa<<" "<<b<<" "<<cmp3(b)<<endl;
            ansa=(ansa+aa)%mods;
        }
    //    cout<<ansa<<" "<<ansb<<endl;
        exgcd(ansb,mods,x,y);
        x=((x%mods)+mods)%mods;
        x=(x*ansa)%mods;
        cout<<x<<endl;
    }
    return 0;
}
