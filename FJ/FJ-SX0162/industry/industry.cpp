/*
Expection: 8pts (#5~#6)
神秘 D2T3 有两处题目更正
甚至监考员说由于收到更正的时间比较晚，考试时间延长 15min，难绷
*/
#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>
#define p3i pair<int,pii>
#define fi first
#define se second
#define pb push_back
#define all(a) (a).begin(),(a).end()
const int inf=0x3f3f3f3f, llinf=0x3f3f3f3f3f3f3f3f;
namespace IO
{
    void read(int &x)
    {
        x=0; char c=getchar(); bool f=0;
        while(!isdigit(c)){ f|=(c=='-'); c=getchar(); }
        while(isdigit(c)){ x=(x<<3)+(x<<1)+(c^48); c=getchar(); }
        if(f) x=-x;
    }
    void write(int x)
    {
        if(x<0){ putchar('-'); x=-x; }
        string s="";
        do{ s+=(x%10)^48; x/=10; }while(x);
        reverse(all(s));
        for(char c:s) putchar(c);
    }
}
namespace W_C_B_H
{
    using namespace IO;
    const int N=100005;
    struct node
    {
        bool sorted;
        vector<node*>son;
        node()
        {
            sorted=0;
            son.clear();
        }
        void output()
        {
            if(son.empty())
            {
                putchar('O');
                return;
            }
            putchar('{');
            for(auto i:son)
            {
                if(i!=*son.begin())
                {
                    putchar(',');
                }
                i->output();
            }
            putchar('}');
        }
    };
    bool cmp(node *x,node *y)
    {
        if(!y || y->son.empty())
        {
            return !x->son.empty();
        }
        if(!x || x->son.empty())
        {
            return 0;
        }
        if(!x->sorted)
        {
            sort(all(x->son),cmp);
            x->sorted=1;
        }
        if(!y->sorted)
        {
            sort(all(y->son),cmp);
            y->sorted=1;
        }
        int lx=x->son.size(), ly=y->son.size(), mn=min(lx,ly);
        for(int i=0;i<mn;i++)
        {
            if(cmp(x->son[i],y->son[i]))
            {
                return 1;
            }
            if(cmp(y->son[i],x->son[i]))
            {
                return 0;
            }
        }
        return lx>ly;
    }
    int c,n,q,fa[N];
    vector<int>e[N];
    vector<node*>a;
    void dfs(int u)
    {
        for(int v:e[u])
        {
            if(v^fa[u])
            {
                fa[v]=u;
                dfs(v);
            }
        }
    }
    void main()
    {
        read(c), read(n);
        for(int i=1,u,v;i<n;i++)
        {
            read(u), read(v);
            e[u].pb(v), e[v].pb(u);
        }
        read(q);
        while(q--)
        {
            int s,t,ox,oy,r,rnk=1;
            read(s), read(t), read(ox), read(oy), read(r);
            a.clear();
            for(int i=0;i<=n;i++)
            {
                node *tmp=new node();
                a.pb(tmp);
                fa[i]=0;
            }
            dfs(s);
            for(int i=1;i<=n;i++)
            {
                for(int j=fa[i];j;j=fa[j])
                {
                    a[j]->son.pb(a[i]);
                    // printf("(%lld,%lld) (%lld,%lld)\n",j,i,a[j],a[i]);
                }
            }
            for(int i=1;i<=n;i++)
            {
                rnk+=cmp(a[i],a[t]);
                // printf("a[%lld]=",i);
                // a[i]->output();
                // puts("");
            }
            // printf("rank(%lld)=%lld\n",t,rnk);
            write((int)(rnk<=r));
            puts("");
        }
    }
}
signed main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    W_C_B_H::main();
    return 0;
}