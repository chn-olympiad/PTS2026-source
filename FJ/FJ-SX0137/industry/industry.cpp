#include<bits/stdc++.h>
#define ll long long
using namespace std;
int c;
int n,m;
vector<int> g[100010];
int s,t,ox,oy,r;
int h[100010];
bool b[100010];
vector<int> a[100010];
inline int check(vector<int> v1,vector<int> v2)
{
    int p=v1.size(),q=v2.size();
    for(register int i=0;i<min(p,q);i++)
    {
        int sss=check(a[v1[i]],a[v2[i]]);
        if(sss==1) return 1;
        if(sss==-1) return -1;
    }
    if(p>q) return 1;
    if(p<q) return -1;
    return 0;
}
inline void dfs(int k)
{
    b[k]=1;
    for(register int i=0;i<g[k].size();i++)
    {
        int x=g[k][i];
        if(b[x]) continue;
        h[x]=h[k]+1,dfs(x);
    }
    b[k]=0;
}
inline void dfs1(int k)
{
    b[k]=1;
    for(register int i=0;i<g[k].size();i++)
    {
        int x=g[k][i];
        if(b[x]) continue;
        dfs1(x);
        a[k].push_back(x);
    }
    sort(a[k].begin(),a[k].end(),[](int x,int y){return (check(a[x],a[y])==1);});
    b[k]=0;
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d",&c);
    scanf("%d",&n);
    for(register int i=1;i<=n-1;i++)
    {
        int u,v;
        scanf("%d%d",&u,&v);
        g[u].push_back(v),g[v].push_back(u);
    }
    h[1]=1,dfs(1);
    int K=0;
    for(register int i=1;i<=n;i++) if(g[i].size()==n-1){K=i;break;}
    scanf("%d",&m);
    while(m--)
    {
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        if(c==1)
        {
            int ans=0;
            if(!ox&&!oy)
            {
                if(s==K)
                {
                    if(t==K) ans++;
                    else if(r>=2) ans++;
                }
                else
                {
                    if(t==s) ans++;
                    else if(r==2&&t==K) ans++;
                    else if(r>=3) ans++;
                }
            }
            else if(!ox&&oy)
            {
                if(s==K)
                {
                    if(r==1) ans++;
                    else if(t!=K) ans+=2;
                    else ans++;
                }
                else
                {
                    if(r==1) ans++;
                    else if(r<=2)
                    {
                        if(t==s) ans++;
                        else ans+=2;
                    }
                    else if(t==s) ans++;
                    else if(t==K) ans+=2;
                    else ans+=3;
                }
            }
            else
            {
                vector<int> vv;vv.clear();
                vv.push_back(s);
                if(s!=t)
                {
                    if(t==K) vv.push_back(K);
                    else if(s==K) vv.push_back(t);
                    else if(t!=s) vv.push_back(K),vv.push_back(t);
                }
                for(register int i=0;i<vv.size();i++)
                {
                    int ss=vv[i];
                    if(!oy)
                    {
                        if(ss==K)
                        {
                           if(t==K) ans++;
                           else if(r>=2) ans++;
                        }
                        else
                        {
                            if(t==ss) ans++;
                            else if(r==2&&t==K) ans++;
                            else if(r>=3) ans++;
                        }
                    }
                    else
                    {
                        if(ss==K)
                        {
                            if(r==1) ans++;
                            else if(s!=K&&t!=K&&s!=t) ans+=3;
                            else if((s!=K&&t==K)||(s==K&&t!=K)) ans+=2;
                            else ans++;
                        }
                        else
                        {
                            if(r==1) ans++;
                            else if(r==2)
                            {
                                if(t==s) ans++;
                                else ans+=2;
                            }
                            else if(t==s) ans++;
                            else if(t==K||s==K) ans+=2;
                            else ans+=3;
                        }
                    }
                }
            }
            printf("%d\n",ans);
            continue;
        }
        for(register int i=1;i<=n;i++) a[i].clear();
        dfs1(s);
        int rk=1;
        for(register int i=1;i<=n;i++) if(check(a[i],a[t])) rk++;
        if(rk<=r) puts("1");
        else puts("0");
    }
    return 0;
}