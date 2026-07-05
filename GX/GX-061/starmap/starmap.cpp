#include<cstdio>
#include<cstring>
#include<algorithm>
#include<bitset>
#include "starmap.h"
typedef long long ll;

const int N=2e3+10;

int count[1<<20];

void init(int c, int t)
{
    for(int i=1;i<(1<<20);i++)
        count[i]=count[i&(i-1)]+1;

    return;
}

bool G[N][N];

std::vector<int> opt[300010];
int top=0;

void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v)
{
    top=0;

    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++)
            G[i][j]=0;

    for(int i=0;i<m;i++)
        G[u[i]][v[i]]=1;

    if(n<=18)//CASE 1:solve
    {
        for(int ti=1;ti<=p;ti++)
        {
            bool flag=0;
            int maxm=0;

            ++top,opt[top].clear();

            for(int s=0;s<(1<<n);s++)
            {
                if(count[s]!=k)
                    continue;

                std::vector<int> vec;

                for(int i=0;i<n;i++)
                    if((s>>i)&1)
                        vec.push_back(i+1);

                int len=vec.size(),sum=(len*(len-1))/2,cnt=0;

                for(int i=0;i<vec.size();i++)
                    for(int j=i+1;j<vec.size();j++)
                        cnt+=G[vec[i]][vec[j]];

                if(sum-cnt>cnt&&sum-2*cnt>maxm)
                {
                    maxm=sum-2*cnt;

                    opt[top]=vec;

                    flag=1;
                    break;
                }
            }

            if(!flag)
            {
                --top;
                break;
            }

            for(int i=0;i<opt[top].size();i++)
                for(int j=i+1;j<opt[top].size();j++)
                    G[opt[top][i]][opt[top][j]]^=1;
        }

        int ans=0;

        for(int i=1;i<=n;i++)
            for(int j=i+1;j<=n;j++)
                ans+=G[i][j];

        report(ans);

        for(int i=1;i<=top;i++)
            invert(opt[i]);

        return;
    }

    if(k==3)//CASE k=3:solve
    {
        for(int i=1;i<=n-2;i++)//from first line
        {
            for(int j=i+2;j<=n;j++)
            {
                if(G[i][j]==0)
                {
                    G[i][j]^=1;
                    G[i][i+1]^=1;
                    G[i+1][j]^=1;

                    ++top;
                    opt[top]=std::vector<int>{i,i+1,j};
                }
            }

            if(G[i][i+1]==0)
            {
                for(int j=i+2;j<=n;j++)
                    if(G[i+1][j]==0)
                    {
                        G[i][j]^=1;
                        G[i][i+1]^=1;
                        G[i+1][j]^=1;

                        ++top;
                        opt[top]=std::vector<int>{i,i+1,j};
                        break;
                    }
            }
        }

        int ans=0;

        for(int i=1;i<=n;i++)
            for(int j=i+1;j<=n;j++)
                ans+=G[i][j];

        report(ans);

        for(int i=1;i<=top;i++)
            invert(opt[i]);

        return;
    }

    report(n*(n-1)/2);
}
