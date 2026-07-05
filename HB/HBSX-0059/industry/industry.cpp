#include <bits/stdc++.h>
using namespace std;
int c,n,m,s,t,o1,o2,r,root,ans,fl;
vector<int> v[100005];
void dfs(int x,int f)
{
    if(fl==1)
    {
        return;
    }
    if(x==t)
    {
        printf("%d\n",ans);
        fl = 1;
        return;
    }
    for(int i = 0;i<v[x].size();i++)
    {
        if(v[x][i]!=f)
        {
            ans++;
            dfs(v[x][i],x);
            ans--;
        }
    }
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d",&c);
    if(c==1)
    {
        scanf("%d",&n);
        for(int i = 1,x,y;i<=n-1;i++)
        {
            scanf("%d%d",&x,&y);
            v[x].push_back(y);
            v[y].push_back(x);
            if(v[x].size()>1)
            {
                root = x;
            }
            else if(v[y].size()>1)
            {
                root = y;
            }
        }
        scanf("%d",&m);
        for(int i = 1;i<=m;i++)
        {
            scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
            if(o1==0&&o2==0)
            {
                if(s==root&&t==root)
                {
                    printf("1\n");
                }
                else if(s==root||t==root)
                {
                    if(r==1)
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
                    if(s==t)
                    {
                        printf("1\n");
                    }
                    else if(r<=2)
                    {
                        printf("0\n");
                    }
                    else
                    {
                        printf("1\n");
                    }
                }
            }
            else if(o1==0||o2==0)
            {
                if(s==root&&t==root)
                {
                    printf("1\n");
                }
                else if(s==root||t==root)
                {
                    if(r==1)
                    {
                        printf("1\n");
                    }
                    else
                    {
                        printf("2\n");
                    }
                }
                else
                {
                    if(r==1)
                    {
                        printf("1\n");
                    }
                    else if(r==2)
                    {
                        printf("2\n");
                    }
                    else
                    {
                        printf("3\n");
                    }
                }
            }
            else
            {
                if(s==root&&t==root)
                {
                    printf("1\n");
                }
                else if(s==root||t==root)
                {
                    if(r==1)
                    {
                        printf("2\n");
                    }
                    else
                    {
                        printf("4\n");
                    }
                }
                else
                {
                    if(r==1)
                    {
                        printf("3\n");
                    }
                    else if(r==2)
                    {
                        printf("7\n");
                    }
                    else
                    {
                        printf("9\n");
                    }
                }
            }
        }
    }
    else if(c==2)
    {
        scanf("%d",&n);
        for(int i = 1,x,y;i<=n-1;i++)
        {
            scanf("%d%d",&x,&y);
            v[x].push_back(y);
            v[y].push_back(x);
        }
        scanf("%d",&m);
        for(int i = 1;i<=m;i++)
        {
            scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
            if(o1==0&&o2==0)
            {
                if(s==t)
                {
                    printf("1\n");
                }
                else
                {
                    printf("0\n");
                }
            }
            else if(o1==0||o2==0)
            {
                printf("1\n");
            }
            else
            {
                ans = 1;
                fl = 0;
                dfs(s,0);
            }
        }
    }
    else if(c==3||c==4)
    {
        scanf("%d",&n);
        for(int i = 1,x,y;i<=n-1;i++)
        {
            scanf("%d%d",&x,&y);
            v[x].push_back(y);
            v[y].push_back(x);
        }
        scanf("%d",&m);
        for(int i = 1;i<=m;i++)
        {
            scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
            if(s==t)
            {
                printf("1\n");
            }
            else
            {
                fl = 0;
                for(int j = 0;j<v[s].size();j++)
                {
                    if(v[s][j]==t)
                    {
                        printf("1\n");
                        fl = 1;
                        break;
                    }
                }
                if(fl==0)
                {
                    printf("0\n");
                }
            }
        }
    }
    return 0;
}
