#include <bits/stdc++.h>
using namespace std;

namespace joker//juhua
{
    constexpr int N = 100010;
    // constexpr int turn[2][2][2][2][3]
    int n,m;
    vector <int> con[N];
    
    void solve()
    {
        scanf("%d",&n);
        for(int u,v,i = 0;i < n - 1;i++)
        {
            scanf("%d %d",&u,&v);
            con[u].push_back(v);
            con[v].push_back(u);
        }
        int p = -1;
        for(int i = 1;i <= n;i++)
            if(con[i].size() != 1)
                p = i;
        assert(p != -1);
        scanf("%d",&m);
        for(int i = 0;i < m;i++)
        {
            int s,t,o1,o2,r;
            scanf("%d %d %d %d %d",&s,&t,&o1,&o2,&r);
            if(s == t)
            {
                printf("%d\n",1);
                continue;
            }
            if(o1)
            {
                if(o2)
                {
                    if(s == p || t == p)
                        printf("%d\n",2 + (r >= 2) * 2);
                    else printf("%d\n",3 + (r >= 2) * 4 + (r >= 3) * 2);
                }
                else
                {
                    if(s == p || t == p)
                        printf("%d\n",1 + (r >= 2));
                    else printf("%d\n",1 + (r >= 2) + (r >= 3));
                }
            }
            else
            {
                if(o2)
                {
                    if(s == p || t == p)
                        printf("%d\n",1 + (r >= 2));
                    else printf("%d\n",1 + (r >= 2) + (r >= 3));
                }
                else
                {
                    if(s == p || t == p)
                        printf("%d\n",(r >= 2));
                    else printf("%d\n",(r >= 3));
                }
            }
        }
        exit(0);
    }
}

namespace jacker//dis
{
    constexpr int N = 100010;
    // constexpr int turn[2][2][2][2][3]
    int n,m,dep[N],fa[N];
    vector <int> con[N];
    
    void cd(int x,int f)
    {
        dep[x] = dep[f] + 1,fa[x] = f;
        for(auto i : con[x])
            if(i != f)
                cd(i,x);
    }

    int dis(int x,int y)//O(\sqrt n)
    {
        int ans = 1;
        while(x != y)
        {
            if(dep[x] < dep[y]) swap(x,y);
            x = fa[x],ans++;
        }
        return ans;
    }

    void solve()
    {
        scanf("%d",&n);
        for(int u,v,i = 0;i < n - 1;i++)
        {
            scanf("%d %d",&u,&v);
            con[u].push_back(v);
            con[v].push_back(u);
        }
        cd(1,0);
        scanf("%d",&m);
        for(int i = 0;i < m;i++)
        {
            int s,t,o1,o2,r;
            scanf("%d %d %d %d %d",&s,&t,&o1,&o2,&r);
            if(o1 + o2 == 0) printf("%d\n",s == t);
            else if(o1 + o2 == 1) printf("%d\n",1);
            else printf("%d\n",dis(s,t));
        }
    }
}

namespace n2222
{
    constexpr int N = 2010;
    vector <int> con[N];
    bool sorted[N];
    int n,m,cmpp[N][N],cnt,cover[N][N],top[N];

    void dfs(int x,int fa)
    {
        for(auto i : con[x])
            if(i != fa)
            {
                dfs(i,x);
                cover[x][top[x]++] = i;
                memcpy(cover[x] + top[x] * sizeof(int),cover[i],
                    top[i] * sizeof(int));
            }
    }

    bool rcmp(int x,int y);

    int cmp(int j,int k)
    {
        // printf("siz %d %d\n",cover[j].size(),cover[k].size());
        if(cmpp[j][k] != -1) return cmpp[j][k];
        if(cmpp[k][j] != -1) return 2 - cmpp[k][j];
        // cnt++;
        // if(cnt % 1000000 == 0) printf("cnt %d\n",cnt);
        // printf("cmp %d %d\n",j,k);
        if(!sorted[j]) 
            sort(cover[j],cover[j] + top[j],rcmp),sorted[j] = true;
        if(!sorted[k])
            sort(cover[k],cover[k] + top[k],rcmp),sorted[k] = true;
        // printf("sort end\n");
        int len = min(top[j],top[k]);
        for(int i = 0;i < len;i++)
        {
            // printf("go to %d %d\n",cover[j][i],cover[k][i]);
            int tmp = cmp(cover[j][i],cover[k][i]);
            // printf("%d %d tmp %d\n",j,k,tmp);
            if(tmp == 2)
                return cmpp[j][k] = 2;
            if(tmp == 0)
                return cmpp[j][k] = 0;
        }
        // printf("xxx %d %d\n",j,k);
        if(top[j] > top[k]) return cmpp[j][k] = 2;
        if(top[k] > top[j]) return cmpp[j][k] = 0;
        return cmpp[j][k] = 1;
    }

    bool rcmp(int x,int y) {return cmp(x,y) > 1;}

    void solve()
    {
        scanf("%d",&n);
        for(int u,v,i = 0;i < n - 1;i++)
        {
            scanf("%d %d",&u,&v);
            con[u].push_back(v);
            con[v].push_back(u);
        }
        scanf("%d",&m);
        for(int i = 0;i < m;i++)
        {
            for(int j = 1;j <= n;j++)
                top[j] = 0;
            int s,t,o1,o2,r;
            scanf("%d %d %d %d %d",&s,&t,&o1,&o2,&r);
            dfs(s,0);
            memset(cmpp,-1,sizeof cmpp);
            int cnt = 1;
            memset(sorted,false,sizeof sorted);
            for(int j = 1;j <= n;j++)
                cnt += rcmp(j,t);
            printf("%d\n",cnt <= r);
        }
    }
}

int c;

int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d",&c);
    if(c == 1)
        joker::solve();
    else if(c == 2)
        jacker::solve();
    else n2222::solve();
    return 0;
}