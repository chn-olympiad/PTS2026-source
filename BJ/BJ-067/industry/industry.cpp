#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define pow power
using namespace std;
template<typename T>void read(T &x)
{
    x=0;
    int f=1;
    char ch=getchar();
    for(;!isdigit(ch);ch=getchar()) if(ch=='-') f=-1;
    for(;isdigit(ch);ch=getchar()) x=(x<<3)+(x<<1)+ch-'0';
    x*=f;
}
template<typename T>void write(T x)
{
    if(x<0)
    {
        putchar('-');
        x=-x;
    }
    if(x>9) write(x/10);
    putchar(x%10+'0');
}
template<typename T>void writeln(T x){write(x);putchar('\n');}
template<typename T>void writesp(T x){write(x);putchar(' ');}
namespace sub1
{
    const int N=1e5+5;
    int deg[N];
    int rt;
    int n;
    int getv(int s,int t,int r)
    {
        if(s==t) return 1;
        if(t!=rt)
            if(s==rt) return r>1;
            else return r>2;
        else if(s==rt) return 1;
        else return r>1;
    }
    vector<int> getc(int s,int t)
    {
        if(s==t) return vector<int>{s};
        vector<int> res;
        res.push_back(s);
        if(s!=rt&&t!=rt) res.push_back(rt);
        res.push_back(t);
        return res;
    }
    void solve()
    {
        read(n);
        for(int i=1;i<n;i++)
        {
            int u,v;
            read(u);read(v);
            deg[u]++;deg[v]++;
        }
        for(int i=1;i<=n;i++)
            if(deg[i]==n-1)
                rt=i;
        int q;
        read(q);
        while(q--)
        {
            int s,t,ox,oy,r;
            read(s);read(t);read(ox);read(oy);read(r);
            vector<int> c=getc(s,t);
            int res=0;
            for(int i=0;i<c.size();i++)
                for(int j=0;j<c.size();j++)
                    if((i==0||ox)&&(j==c.size()-1||oy==1))
                    {
                        res+=getv(c[i],c[j],r);
                    }
            writeln(res);
        }
    }
}
namespace sub2
{
    const int N=1e5+5;
    struct node
    {
        int v,nxt;
    } edge[N<<1];
    int head[N],cnt;
    void add(int x,int y)
    {
        edge[++cnt]={y,head[x]};
        head[x]=cnt;
    }
    int top[N],son[N],siz[N],dep[N];
    int fa[N];
    void dfs1(int x)
    {
        siz[x]=1;
        for(int i=head[x];i!=-1;i=edge[i].nxt)
        {
            int v=edge[i].v;
            if(v==fa[x]) continue;
            fa[v]=x;
            dep[v]=dep[x]+1;
            dfs1(v);
            siz[x]+=siz[v];
            if(siz[son[x]]<siz[v]) son[x]=v;
        }
    }
    void dfs2(int x,int tp)
    {
        top[x]=tp;
        if(son[x]) dfs2(son[x],tp);
        for(int i=head[x];i!=-1;i=edge[i].nxt)
        {
            int v=edge[i].v;
            if(v==fa[x]||v==son[x]) continue;
            dfs2(v,v);
        }
    }
    int lca(int x,int y)
    {
        while(top[x]!=top[y])
        {
            if(dep[top[x]]<dep[top[y]]) swap(x,y);
            x=fa[top[x]];
        }
        return dep[x]<dep[y]?x:y;
    }
    int dist(int x,int y){return dep[x]+dep[y]-(dep[lca(x,y)]<<1);}
    int n;
    void solve()
    {
        memset(head,-1,sizeof(head));
        read(n);
        for(int i=1;i<n;i++)
        {
            int u,v;
            read(u);read(v);
            add(u,v);
            add(v,u);
        }
        dfs1(1);
        dfs2(1,1);
        int q;
        read(q);
        while(q--)
        {
            int s,t,ox,oy,r;
            read(s);read(t);read(ox);read(oy);read(r);
            if(!ox&&!oy) writeln((int)(s==t));
            else if(ox&&oy) writeln(dist(s,t)+1);
            else writeln(1);
        }
    }
}
namespace sub4
{
    const int N=2000+5;
    struct node
    {
        int v,nxt;
    } edge[N<<1];
    int head[N],cnt;
    void add(int x,int y)
    {
        edge[++cnt]={y,head[x]};
        head[x]=cnt;
    }
    int f[N][N];
    int rnk[N];
    int deg[N];
    int n;
    priority_queue<pair<vector<int>,int> > q; 
    int tot;
    vector<int> info[N];
    int sum[N];
    void solve(int rt)
    {
        for(int i=1;i<=n;i++) deg[i]=0;
        for(int x=1;x<=n;x++)
            for(int i=head[x];i!=-1;i=edge[i].nxt)
                deg[x]++;
        for(int i=1;i<=n;i++) rnk[i]=0,info[i].clear();
        tot=0;
        for(int i=1;i<=n;i++) info[i].push_back(0);
        deg[rt]++;
        for(int i=1;i<=n;i++) if(deg[i]==1) q.push(make_pair(info[i],i));
        // for(int i=1;i<=n;i++) cout<<rnk[i]<<" ";cout<<endl;
        while(!q.empty())
        {
            vector<int> z=q.top().first;++tot;
            while(!q.empty()&&q.top().first==z)
            {
                int x=q.top().second;
                // cout<<"**"<<tot<<" "<<x<<endl;
                rnk[x]=tot;
                q.pop();
                for(int i=head[x];i!=-1;i=edge[i].nxt)
                {
                    int v=edge[i].v;
                    if(!deg[v]) continue;
                    info[v].push_back(-rnk[x]);
                    deg[v]--;
                    if(deg[v]==1)
                    {
                        sort(info[v].begin(),info[v].end());
                        // cout<<"**"<<v<<" ";for(int k:info[v]) cout<<k<<" ";cout<<endl; 
                        deg[v]=0;
                        q.push(make_pair(info[v],v));
                    }
                }
            }
        }
        // for(int i=1;i<=n;i++) cout<<rnk[i]<<" ";cout<<endl;
        for(int i=1;i<=n;i++) sum[i]=0;
        for(int i=1;i<=n;i++) sum[rnk[i]-1]++;
        for(int i=n;i>=1;i--) sum[i]+=sum[i+1];
        for(int i=1;i<=n;i++) f[rt][i]=sum[rnk[i]]+1;
        // for(int i=1;i<=n;i++) cout<<rt<<" "<<i<<" "<<f[rt][i]<<endl;
        // exit(0);
    }
    void solve()
    {
        memset(head,-1,sizeof(head));
        read(n);
        for(int i=1;i<n;i++)
        {
            int u,v;
            read(u);read(v);
            add(u,v);
            add(v,u);
        }
        for(int rt=1;rt<=n;rt++) solve(rt);
        // solve(1);
        int q;
        read(q);
        while(q--)
        {
            int s,t,ox,oy,r;
            read(s);read(t);read(ox);read(oy);read(r);
            writeln((int)(f[s][t]<=r));
        }
    }
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int cid;
    read(cid);
    if(cid==1) sub1::solve();    
    if(cid==2) sub2::solve();
    if(cid>=5&&cid<=8) sub4::solve();
    // cerr<<1.0*clock()/CLOCKS_PER_SEC<<endl;
    return 0;
}