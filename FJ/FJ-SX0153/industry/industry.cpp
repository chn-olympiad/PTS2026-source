#include<bits/stdc++.h>
using namespace std;
int n;
vector<int> v[100005];
int st[100005][20];
int dep[100005];
void dfs(int x,int fa)
{
    dep[x]=dep[fa]+1;
    st[x][0]=fa;
    for(int y:v[x]) if(y!=fa) dfs(y,x);
}
void init()
{
    for(int t=1;t<20;t++) for(int i=1;i<=n;i++) st[i][t]=st[st[i][t-1]][t-1];
}
int lca(int x,int y)
{
    if(dep[x]>dep[y]) swap(x,y);
    for(int t=19;t>=0;t--) if(dep[st[y][t]]>=dep[x]) y=st[y][t];
    for(int t=19;t>=0;t--) if(st[x][t]!=st[y][t]) x=st[x][t],y=st[y][t];
    if(x==y) return x;
    else return st[x][0];
}
int dis(int x,int y)
{
    int ll=lca(x,y);
    return dep[x]+dep[y]-dep[ll]*2;
}
void solve1()
{
    dfs(1,1);
    init();
    int Q;
    scanf("%d",&Q);
    while(Q--)
    {
        int s,t,ox,oy,r;
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        if(ox+oy==0)
        {
            if(s==t) printf("1\n");
            else printf("0\n");
        }
        else if(ox+oy==1) printf("1\n");
        else printf("%d\n",dis(s,t)+1);
    }
    return;
}
void solve2()
{
    int ct=1;
    for(int i=1;i<=n;i++) if(v[i].size()>1) ct=i;
    int Q;
    scanf("%d",&Q);
    while(Q--)
    {
        int s,t,ox,oy,r;
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        if(ox+oy==0 || s==t)
        {
            if(s==ct)
            {
                if(r==1)
                {
                    if(t==ct) printf("1\n");
                    else printf("0\n");
                }
                else printf("1\n");
            }
            else
            {
                if(r==1)
                {
                    if(t==s) printf("1\n");
                    else printf("0\n");
                }
                else if(r==2)
                {
                    if(t==ct || t==s) printf("1\n");
                    else printf("0\n");
                }
                else printf("1\n");
            }
        }
        else if(ox+oy==1)
        {
            if(s==ct || t==ct)
            {
                if(r==1) printf("1\n");
                else printf("2\n");
            }
            else
            {
                if(r==1) printf("1\n");
                else if(r==2) printf("2\n");
                else printf("3\n");
            }
        }
        else
        {
            if(s==ct || t==ct)
            {
                if(r==1) printf("2\n");
                else printf("4\n");
            }
            else
            {
                if(r==1) printf("3\n");
                else if(r==2) printf("7\n");
                else printf("9\n");
            }
        }
    }
    return;
}
vector<int> sub[2005];
int jiyi[2005][2005];
int nowl;
bool cmp(int x,int y)
{
    if(jiyi[x][y]>=nowl) return jiyi[x][y]-nowl;
    int p=sub[x].size(),q=sub[y].size();
    for(int i=0;i<min(p,q);i++)
    {
        if(cmp(sub[x][i],sub[y][i]))
        {
            jiyi[x][y]=nowl+1;
            return 1;
        }
        if(cmp(sub[y][i],sub[x][i]))
        {
            jiyi[x][y]=nowl;
            return 0;
        }
    }
    jiyi[x][y]=nowl+(p>q);
    return (p>q);
}
void dfs2(int x,int fa)
{
    for(int y:v[x]) if(y!=fa)
    {
        dfs2(y,x);
        sub[x].push_back(y);
        for(int j:sub[y]) sub[x].push_back(j);
    }
    sort(sub[x].begin(),sub[x].end(),cmp);
}
void solve3()
{
    int Q;
    scanf("%d",&Q);
    while(Q--)
    {
        // cout << Q << endl;
        nowl+=100;
        int s,t,ox,oy,r;
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        for(int i=1;i<=n;i++) sub[i].clear();
        if(s==t)
        {
            printf("1\n");
            continue;
        }
        dfs2(s,0);
        int ans=0;
        for(int i=0;i<sub[s].size();i++)
        {
            if(i>r-2)
            {
                if(i==0) break;
                if(cmp(sub[s][i],sub[s][i-1]) || cmp(sub[s][i-1],sub[s][i])) break;
            }
            if(sub[s][i]==t) ans=1;
        }
        printf("%d\n",ans);
    }
    return;
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int tp;
    scanf("%d",&tp);
    scanf("%d",&n);
    for(int i=1;i<n;i++)
    {
        int x,y;
        scanf("%d%d",&x,&y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    if(tp==2)
    {
        solve1();
        return 0;
    }
    if(tp==1)
    {
        solve2();
        return 0;
    }
    if(tp>=5 && tp<=8)
    {
        solve3();
        return 0;
    }
    return 0;
}