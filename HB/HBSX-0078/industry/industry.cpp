#include <bits/stdc++.h>
using namespace std;

const int N = 1e5+5;

int n;
vector<int> g[N];

namespace sub1
{
    int fa[N],deg[N],rt;
    int cmp(int x,int y)
    {
        if(x!=rt)
        {
            if(y==x) return 1;
            else if(y==rt) return 2;
            else return 3;
        } 
        else
        {
            if(y==x) return 1;
            else return 2;
        }
    }
    void solve()
    {
        cin>>n;
        for(int i=1;i<=n;i++)
            deg[i]=0;
        for(int i=1;i<n;i++)
        {
            int u,v;
            cin>>u>>v;
            deg[u]++;
            deg[v]++;
        }
        for(int i=1;i<=n;i++)
            if(deg[i]>1)
                rt=i;
        for(int i=1;i<=n;i++)
            if(i!=rt)
                fa[i]=rt;
        int q;
        cin>>q;
        while(q--)
        {
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;    
            vector<int> X,Y;
            if(ox==0) X.push_back(s);
            else
            {
                int ss=s,flag=0;;
                while(ss)
                {
                    if(ss==rt) flag=1;
                    X.push_back(ss);
                    ss=fa[ss];
                }
                ss=t;
                if(t!=s)
                while(ss)
                {
                    if(!(flag && ss==rt))
                    X.push_back(ss);
                    ss=fa[ss];
                }
            }
            if(oy==0) Y.push_back(t);
            else
            {
                int ss=s,flag=0;;
                while(ss)
                {
                    if(ss==rt) flag=1;
                    Y.push_back(ss);
                    ss=fa[ss];
                }
                ss=t;
                if(t!=s)
                while(ss)
                {
                    if(!(flag && ss==rt))
                    Y.push_back(ss);
                    ss=fa[ss];
                }
            }
            int cnt=0;
            for(auto i:X)
            {
                for(auto j:Y)
                {
                    cnt+=(cmp(i,j)<=r);
                }
            }
            cout<<cnt<<'\n';
        }

        

    }
}

namespace sub2
{
    int fa[N],deg[N],rt;
    bool leaf[N];
    int cmp(int x,int y)
    {
        return x==y?1:n+1;
    }
    void solve()
    {
        cin>>n;
        for(int i=1;i<=n;i++)
            deg[i]=leaf[i]=0;
        for(int i=1;i<=n;i++)
        {
            int u,v;
            cin>>u>>v;
            deg[u]++;
            deg[v]++;
        }
        for(int i=1;i<=n;i++)
            if(deg[i]>1)
                rt=i;
        for(int i=1;i<=n;i++)
            if(i!=rt)
                fa[i]=rt;
        int q;
        cin>>q;
        while(q--)
        {
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;    
            vector<int> X,Y;
            if(ox==0) X.push_back(s);
            else
            {
                int ss=s,flag=0;;
                while(ss)
                {
                    if(ss==rt) flag=1;
                    X.push_back(ss);
                    ss=fa[ss];
                }
                ss=t;
                if(t!=s)
                while(ss)
                {
                    if(!(flag && ss==rt))
                    X.push_back(ss);
                    ss=fa[ss];
                }
            }
            if(oy==0) Y.push_back(t);
            else
            {
                int ss=s,flag=0;;
                while(ss)
                {
                    if(ss==rt) flag=1;
                    Y.push_back(ss);
                    ss=fa[ss];
                }
                ss=t;
                if(t!=s)
                while(ss)
                {
                    if(!(flag && ss==rt))
                    Y.push_back(ss);
                    ss=fa[ss];
                }
            }
            int cnt=0;
            for(auto i:X)
            {
                for(auto j:Y)
                {
                    cnt+=(cmp(i,j)<=r);
                }
            }
            cout<<cnt<<'\n';
        }
    }
}

int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c;
    cin>>c;
    switch(c)
    {
        case 1:
            sub1::solve();
            break;
        case 2:
            sub2::solve();
            break;
        default:;
            // puts("luogu user uid:747908 afoed on 8th march 2026 13:15");
    }
    return 0;
}