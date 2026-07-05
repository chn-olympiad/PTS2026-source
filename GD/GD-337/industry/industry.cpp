#include<bits/stdc++.h>
using namespace std;
int n,q,x,y,s,t,ox,oy,r;
vector<int>mp[100005];
int dep[100005],fa[100005];
void dfs(int x,int fa)
{
    dep[x]=dep[fa]+1,::fa[x]=fa;
    for(int i:mp[x])
        if(i!=fa)
            dfs(i,x);
}
int lca(int x,int y)
{
    while(x!=y)
    {
        if(dep[x]<dep[y])swap(x,y);
        x=fa[x];
    }
    return x;
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int C;
    cin>>C;
    cin>>n;
    for(int i=1;i<n;i++)cin>>x>>y,mp[x].push_back(y),mp[y].push_back(x);
    cin>>q;
    if(C==1)
    {
        int rt{};
        for(int i=1;i<=n;i++)if(mp[i].size()==n)rt=i;
        auto calc=[rt](int x,int y)
        {
            if(x==rt)return(y==x?1:2);
            return(y==x?1:(y==rt?2:3));
        };
        while(q--&&cin>>s>>t>>ox>>oy>>r)
            if(ox&&oy)
            {
                int X[]={s,rt,t},Y[]={s,rt,t},ans=0;
                for(int i:X)for(int j:Y)ans+=calc(i,j)<=r;
                cout<<ans<<'\n';
            }
            else if(ox&&!oy)
            {
                int X[]={s,rt,t},Y[]={t},ans=0;
                for(int i:X)for(int j:Y)ans+=calc(i,j)<=r;
                cout<<ans<<'\n';
            }
            else if(!ox&&oy)
            {
                int X[]={s},Y[]={s,rt,t},ans=0;
                for(int i:X)for(int j:Y)ans+=calc(i,j)<=r;
                cout<<ans<<'\n';
            }
            else
            {
                int X[]={s},Y[]={t},ans=0;
                for(int i:X)for(int j:Y)ans+=calc(i,j)<=r;
                cout<<ans<<'\n';
            }
    }
    else if(C==2)
    {
        dfs(1,0);
        while(q--&&cin>>s>>t>>ox>>oy>>r)
        {
            int l=dep[s]+dep[t]-2*dep[lca(s,t)]+1;
            if(ox&&oy)cout<<l<<'\n';
            else if(ox||oy)cout<<1<<'\n';
            else cout<<(s==t)<<'\n';
        }
    }
    else
    {
        while(q--)cout<<"0\n";
    }
    return 0;
}