#include <bits/stdc++.h>
#define pii pair<int,int> 
using namespace std;
const int N=1e5+5;

int c,n,fa[N][25],dep[N],q,cnt[N],tp,f[2005][2005],fr[N];
vector<int> a[N];

void dfs1(int x)
{
    for(int i=1;i<=20;i++)
        fa[x][i]=fa[fa[x][i-1]][i-1];
    for(int i=0;i<a[x].size();i++)
    {
        int y=a[x][i];
        if(y==fa[x][0])
            continue;
        fa[y][0]=x;
        dep[y]=dep[x]+1;
        dfs1(y);
    }
}

int lca(int x,int y)
{
    if(dep[x]<dep[y])
        swap(x,y);
    int h=dep[x]-dep[y];
    for(int i=20;i>=0;i--)
        if((1<<i)&h)
            x=fa[x][i];
    if(x==y)
        return x;
    for(int i=20;i>=0;i--)
        if(fa[x][i]!=fa[y][i])
        {
            x=fa[x][i];
            y=fa[y][i];
        }
    return fa[x][0];
}

int check(int x,int y,int r)
{
    if(x==y)
        return 1;
    if(x==tp)
        return r>=2;
    if(y==tp)
        return r>=2;
    return r>=3;
}

int tot=0;
void dfs2(int x)
{
    f[x][x]=-tot;
    int p=fr[x];
    while(p)
    {
        f[p][x]=-tot;
        f[x][p]=tot;
        p=fr[p];
    }
    for(int i=0;i<a[x].size();i++)
    {
        int y=a[x][i];
        if(y==fr[x])
            continue;
        fr[y]=x;
        dfs2(y);
    }
}

int cpr(int x,int y);
int p;
int cmp(int u,int v)
{
    if(fr[u]==p)
        return 1;
    if(fr[v]==p)
        return 0;
    return !cpr(u,v);
}

int cpr(int x,int y)
{
    if(f[x][y]==tot)
        return 1;
    if(f[x][y]==-tot)
        return 0;

    if(a[x].size()==1 && a[y].size()==1)
    {
        f[x][y]=f[y][x]=-tot;
        return cpr(x,y);
    }

    if(a[x].size()==1)
    {
        f[x][y]=tot;
        f[y][x]=-tot;
        return cpr(x,y);
    }

    if(a[y].size()==1)
    {
        f[x][y]=-tot;
        f[y][x]=tot;
        return cpr(x,y);
    }
    
    p=x;
    sort(a[x].begin(),a[x].end(),cmp);
    p=y;
    sort(a[y].begin(),a[y].end(),cmp);
    int len=min((int)a[x].size()-1,(int)a[y].size()-1),rt=0;
    for(int i=0;i<len;i++)
    {
        int u=cpr(a[x][i],a[y][i]);
        int v=cpr(a[y][i],a[x][i]);
        if(u)
        {
            rt=1;
            break;
        }
        if(v)
        {
            rt=-1;
            break;
        }
    }
    if(!rt)
    {
        if(a[x].size()<a[y].size())
            rt=1;
        if(a[x].size()>a[y].size())
            rt=-1;
    }
    if(rt==1)
    {
        f[x][y]=tot;
        f[y][x]=-tot;
    }
    else if(rt==-1)
    {
        f[x][y]=-tot;
        f[y][x]=tot;
    }
    else
        f[x][y]=f[y][x]=-tot;
    return cpr(x,y);
}

void solve(int s,int t,int ox,int oy,int r)
{
    if(c==1)
    {
        int ans=0;
        if(s==t)
            ans=check(s,t,r);
        else if(!ox && !oy)
            ans=check(s,t,r);
        else if(!ox)
        {
            ans+=check(s,s,r);
            ans+=check(s,t,r);
            if(s!=tp && t!=tp)
                ans+=check(s,tp,r);
        }
        else if(!oy)
        {
            ans+=check(s,t,r);
            ans+=check(t,t,r);
            if(s!=tp && t!=tp)
                ans+=check(tp,t,r);
        }
        else
        {
            ans+=check(s,s,r);
            ans+=check(t,t,r);
            ans+=check(s,t,r);
            ans+=check(t,s,r);
            if(s!=tp && t!=tp)
            {
                ans+=check(s,tp,r);
                ans+=check(t,tp,r);
                ans+=check(tp,s,r);
                ans+=check(tp,t,r);
                ans+=check(tp,tp,r);
            }
        }
        printf("%d\n",ans);
        return;
    }

    if(c==2)
    {
        if(!ox && !oy)
        {
            if(s==t)
                printf("1\n");
            else
                printf("0\n");
        }
        else if(!ox || !oy)
            printf("1\n");
        else
            printf("%d\n",dep[s]+dep[t]-2*dep[lca(s,t)]+1);
        return;
    }

    if(c>=5 && c<=8)
    {
        tot++;
        for(int i=1;i<=n;i++)
            fr[i]=0;
        dfs2(s);
        int cnt=1;
        for(int i=1;i<=n;i++)
            cnt+=cpr(t,i);
        if(cnt<=r)
            printf("1\n");
        else
            printf("0\n");
        return;
    }
}

int main( void )
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d%d",&c,&n);
    for(int i=1;i<n;i++)
    {
        int x,y;
        scanf("%d%d",&x,&y);
        a[x].push_back(y);
        a[y].push_back(x);
        cnt[x]++;
        cnt[y]++;
    }
    dfs1(1);

    tp=1;
    for(int i=2;i<=n;i++)
        if(cnt[i]>1)
        {
            tp=i;
            break;
        }

    scanf("%d",&q);
    while(q--)
    {
        int s,t,ox,oy,r;
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        solve(s,t,ox,oy,r);
    }

    return 0;
}