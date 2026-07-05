#include <cstdio>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;
const int N=100100;
const int SMALLN=2010;
int n,m;
vector <int> G[N];
int dep[N],up[N][20];
void LCA_dfs(int u,int fa)
{
    up[u][0]=fa;
    dep[u]=dep[fa]+1;
    for(int i=0;i<G[u].size();i++)
    {
        int v=G[u][i];
        if(v==fa) continue;
        LCA_dfs(v,u);
    }
}
void LCA_prepare()
{
    LCA_dfs(1,0);
    for(int i=1;i<=17;i++)
    {
        for(int j=1;j<=n;j++)
        {
            up[j][i]=up[up[j][i-1]][i-1];
        }
    }
}
int LCA(int u,int v)
{
    if(dep[u]<dep[v])
    {
        int t=u;u=v;v=t;
    }
    for(int i=17;i>=0;i--)
    {
        if(dep[u]-(1<<i)>=dep[v])
        {
            u=up[u][i];
        }
    }
    if(u==v) return u;
    for(int i=17;i>=0;i--)
    {
        if(up[u][i]!=up[v][i])
        {
            u=up[u][i];
            v=up[v][i];
        }
    }
    return up[u][0];
}
////////////////////////////////////////////////////////////////////////////////
int degree[N];
int tmp_ans[2][2][4]={{{0,3,7,9},{0,2,4,4}},{{0,2,4,4},{0,1,1,1}}};
inline int min(int a,int b)
{
    return (a < b) ? a : b;
}
////////////////////////////////////////////////////////////////////////////////
int father[SMALLN];
void dfs_topu(int u,int fa)
{
    for(int i=0;i<G[u].size();i++)
    {
        int v=G[u][i];
        if(v==fa) continue;
        dfs_topu(v,u);
        father[v]=u;
        degree[u]++;
    }
}
struct node
{
    int id;
    vector <int> son;
    void init(int i)
    {
        id=i;son.clear();
    }
    bool operator < (const node b) const
    {
        int len=min(son.size(),b.son.size());
        int ok=0;
        for(int i=0;i<len;i++)
        {
            if(son[i]<b.son[i])
            {
                ok=-1;break;
            }
            else if(son[i]>b.son[i])
            {
                ok=1;break;
            }
        }
        if(ok==0)
        {
            if(son.size()<b.son.size()) ok=-1;
            else if(son.size()>b.son.size()) ok=1;
        }
        return (ok==1);
    }
};
node arra[SMALLN];
int re_id[SMALLN];
int big_cmp(int a,int b)
{
    return (a > b);
}
void id_topu(int root)
{
    priority_queue <node> que;
    while(!que.empty()) que.pop();
    for(int i=1;i<=n;i++)
    {
        arra[i].init(i);
        re_id[i]=0;
    }
    int already=0;
    int last=0;
    for(int i=1;i<=n;i++)
    {
        if(degree[i]==0)
        {
//            arra[i].son.push_back(1);
            already++;
            re_id[i]=1;
            last=i;
            que.push(arra[i]);
        }
    }
    int tmp_size=0;
    while(!que.empty())
    {
        node tmp=que.top();
        que.pop();
        int u=tmp.id;
        int v=father[u];
        if(v==0) continue;
        arra[v].son.push_back(re_id[u]);
        tmp_size=arra[u].son.size();
        for(int i=0;i<tmp_size;i++)
        {
            arra[v].son.push_back(arra[u].son[i]);
        }
        degree[v]--;
        if(degree[v]==0)
        {
            sort(arra[v].son.begin(),arra[v].son.end(),big_cmp);
            already++;
            if(!(arra[v]<arra[last]) && !(arra[last]<arra[v]))
            {
                re_id[v]=re_id[last];
            }
            else
            {
                re_id[v]=already;
            }
            last=v;
            que.push(arra[v]);
        }
    }
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c;
    scanf("%d",&c);
    if(c==1)
    {
        scanf("%d",&n);
        for(int i=1;i<n;i++)
        {
            int u,v;
            scanf("%d%d",&u,&v);
            degree[u]++;degree[v]++;
        }
        int root=0;
        for(int i=1;i<=n;i++)
        {
            if(degree[i]==n-1)
            {
                root=i;break;
            }
        }
        scanf("%d",&m);
        while(m--)
        {
            int s,t,ox,oy,r;
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            if(ox==0 && oy==0)
            {
                if(r>=3-(s==root)-(t==root))
                {
                    printf("1\n");
                }
                else
                {
                    printf("0\n");
                }
            }
            else if((ox==0 && oy==1) || (ox==1 && oy==0))
            {
                int ans=min(r,3-(s==root)-(t==root));
                printf("%d\n",ans);
            }
            else
            {
                int ans=tmp_ans[(s==root)][(t==root)][min(r,3)];
                printf("%d\n",ans);
            }
        }
    }
    else if(c==2)
    {
        scanf("%d",&n);
        for(int i=1;i<n;i++)
        {
            int u,v;
            scanf("%d%d",&u,&v);
            G[u].push_back(v);
            G[v].push_back(u);
        }
        LCA_prepare();
        scanf("%d",&m);
        while(m--)
        {
            int s,t,ox,oy,r;
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            if(ox==1 && oy==1)
            {
                int lca=LCA(s,t);
                printf("%d\n",dep[s]+dep[t]-dep[lca]*2+1);
            }
            else if(ox==0 && oy==0)
            {
                if(s!=t)
                {
                    printf("0\n");
                }
                else
                {
                    printf("1\n");
                }
            }
            else
            {
                printf("1\n");
            }
        }
    }
    else if(c>=5 && c<=8)
    {
        scanf("%d",&n);
        for(int i=1;i<n;i++)
        {
            int u,v;
            scanf("%d%d",&u,&v);
            G[u].push_back(v);
            G[v].push_back(u);
        }
        scanf("%d",&m);
        while(m--)
//        for(int num=1;num<=100;num++)
        {
            int s,t,ox,oy,r;
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            for(int i=1;i<=n;i++)
            {
                father[i]=0;
                degree[i]=0;
            }
            dfs_topu(s,0);
            id_topu(s);
            /*
            for(int i=1;i<=n;i++)
            {
                printf("%d ",re_id[i]);
            }
            printf("\n");
            */
            int cnt=1;
            for(int i=1;i<=n;i++)
            {
                if(re_id[i]>re_id[t])
                {
                    cnt++;
                }
            }
//            if(num==41)
//            {
//                int tmp=1;
//            }
            if(cnt<=r)
            {
                putchar('1');
                putchar('\n');
            }
            else
            {
                putchar('0');
                putchar('\n');
            }
        }
    }
    fclose(stdin);fclose(stdout);
    return 0;
}
