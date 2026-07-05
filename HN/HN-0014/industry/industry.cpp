#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
vector<int> a[N];
int c,n;
namespace work1
{
    int rt;
    int f(int x,int y)
    {
        if(x==y) return 1;
        else if(x==rt) return 2;
        else return y==rt?2:3;
    }
    void main()
    {
        for(int i=1;i<=n;i++) if(a[i].size()==n-1) rt=i;
        int q;
        cin>>q;
        while(q--)
        {
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            auto path=[&](int x,int y)
            {
                if(x==y) return vector<int>{x};
                vector<int> vt{x,y};
                if(x!=rt&&y!=rt) vt.push_back(rt);
                return vt;
            };
            vector<int> a=ox?path(s,t):vector<int>{s};
            vector<int> b=oy?path(s,t):vector<int>{t};
            int ans=0;
            for(int i:a) for(int j:b) ans+=f(i,j)<=r;
            cout<<ans<<'\n';
        }
    }
}
namespace work2
{
    int fa[N],d[N];
    void dfs(int x)
    {
        d[x]=d[fa[x]]+1;
        for(int to:a[x]) if(to!=fa[x]) fa[to]=x,dfs(to);
    }
    bitset<N> book;
    void main()
    {
        dfs(1);
        int q;
        cin>>q;
        while(q--)
        {
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            auto path=[&](int x,int y)
            {
                vector<int> vt;
                while(x!=y)
                {
                    if(d[x]<d[y]) swap(x,y);
                    vt.emplace_back(x),x=fa[x];
                }
                vt.emplace_back(x);
                return vt;
            };
            vector<int> a=ox?path(s,t):vector<int>{s};
            vector<int> b=oy?path(s,t):vector<int>{t};
            int ans=0;
            for(int i:a) book[i]=1;
            for(int i:b) ans+=book[i];
            for(int i:a) book[i]=0;
            cout<<ans<<'\n';
        }
    }
}
namespace work3
{
    int fa[N],d[N];
    vector<int> b[N];
    string val[N];
    bool cmp4(int x,int y){return val[x]>val[y];}
    void dfs(int x)
    {
        d[x]=d[fa[x]]+1;
        for(int to:a[x]) if(to!=fa[x]) fa[to]=x,dfs(to),b[x].push_back(to);
        sort(b[x].begin(),b[x].end(),cmp4);
        val[x]+='1';
        for(int i:b[x]) val[x]+=val[i];
        val[x]+='0';
    }
    int p[N],rk[N];
    int ans[N];
    struct node{int id,x,r;};
    vector<node> ask[N];
    int dfscmp(int x,int y) //判断x是不是比y大
    {
        int p=0,q=0;
        while(p<b[x].size()&&q<b[y].size())
        {
            int k=dfscmp(b[x][p],b[y][q]);
            if(k!=0) return k;
            p++,q++;
        }
        if(p==b[x].size()&&q==b[y].size()) return 0;
        if(p==b[x].size()) return -1;
        else return 1;
    }
    void dfs2(int x)
    {
        auto tmp1=b[x],tmp2=b[fa[x]];
        if(x!=1)
        {
            b[fa[x]].erase(find(b[fa[x]].begin(),b[fa[x]].end(),x));
            int p=0;
            while(p<b[x].size()&&dfscmp(b[x][p],fa[x])==1) p++;
            b[x].insert(b[x].begin()+p,fa[x]);
        }
        for(auto i:ask[x]) ans[i.id]=b[x][0]==i.x;
        for(int to:a[x]) if(to!=fa[x]) dfs2(to);
        if(x!=1) b[x]=tmp1,b[fa[x]]=tmp2;
    }
    void main()
    {
        dfs(1);
        for(int i=1;i<=n;i++) p[i]=i;
        sort(p+1,p+1+n,cmp4);
        int q;
        cin>>q;
        for(int i=1;i<=q;i++)
        {
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            if(!ox&&!oy) ask[s].push_back({i,t,r});
            else ans[i]=-1;
        }
        dfs2(1);
        for(int i=1;i<=q;i++) cout<<ans[i]<<'\n';
    }
}
namespace work4
{
    int fa[N],d[N];
    string val[N];
    bool cmp(int x,int y){return val[x]>val[y];}
    void dfs(int x)
    {
        d[x]=d[fa[x]]+1;
        vector<int> son;
        for(int to:a[x]) if(to!=fa[x]) fa[to]=x,dfs(to),son.emplace_back(to);
        sort(son.begin(),son.end(),cmp);
        val[x]="1";
        for(int i:son) val[x]+=val[i];
        val[x]+="0";
    }
    int p[N],rk[N];
    struct node{int id,x,r;};
    vector<node> ask[N];
    int ans[N];
    int main()
    {
        int q;
        cin>>q;
        for(int i=1;i<=q;i++)
        {
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            ask[s].push_back({i,t,r});
            ans[i]=-1;
        }
        for(int rt=1;rt<=n;rt++)
        {
            fa[rt]=0,dfs(rt);
            for(int i=1;i<=n;i++) p[i]=i;
            sort(p+1,p+1+n,cmp);
            for(int i=1,j=0;i<=n;i++)
                if(i==1||val[p[i-1]]!=val[p[i]]) rk[p[i]]=i;
                else rk[p[i]]=rk[p[i-1]];
            for(auto i:ask[rt]) ans[i.id]=rk[i.x]<=i.r;
        }
        for(int i=1;i<=q;i++) cout<<ans[i]<<'\n';
        return 0;
    }
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>n;
    for(int i=1;i<n;i++)
    {
        int x,y;
        cin>>x>>y;
        a[x].emplace_back(y);
        a[y].emplace_back(x);
    }
    if(c==1) work1::main();
    else if(c==2) work2::main();
    else if(c<=4) work3::main();
    else work4::main();
    return 0;
}