#include <cstdio>
#include <iostream>
#include <cmath>
#include <cstdint>
#include <algorithm>
#include <cstring>
#include <iomanip>
#include <string>
#include <cctype>
#include <cfloat>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <bitset>
#include <stack>
#include <queue>
#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include <list>

using namespace std;
int c,t;
namespace S123
{
    const int maxn=20;
    int n,k;
    char s[maxn];
    char t[maxn];
    bool dfs(int np,int sz)
    {
        if(np==sz)
        {
            t[np+1]='\0';
            //printf("CHECK %s...\n",t+1);
            bool hsemt=0;
            int cnt=0;
            for(int i=1;i<=sz;++i)
            {
                bool is_ng=1;
                bool is_limit=1;
                for(int j=i;j<=sz;++j)
                {
                    if(t[j]>s[j-i+1]&&(is_limit||!is_ng))
                    {
                        is_ng=0;
                        is_limit=0;
                    }
                    if(t[j]==s[j-i+1]&&is_limit)
                    {

                    }
                    if(t[j]<s[j-i+1]&&is_ng)
                    {
                        is_limit=0;
                    }
                    if(is_ng&&(!is_limit||j-i+1<n))
                    {
                        ++cnt;
                        //printf("\t(%d %d) is less than s\n",i,j);
                    }
                    if(is_limit&&j-i+1==n)
                    {
                        hsemt=1;
                        //printf("\t(%d %d) is empty to s\n",i,j);
                    }
//                    if(t[j]==s[j-i+1]&&is_limit)
//                    {
//                        if(j-i+1==n)
//                        {
//                            hsemt=1;
//                            printf("\t(%d %d) is empty to s\n",i,j);
//                        }
//                        else if(j-i+1<n)
//                        {
//                            ++cnt;
//                            printf("\t(%d %d) is less than s\n",i,j);
//                        }
//                    }
//                    if(is_ng&&(!is_limit||t[j]<s[i-j+1]))
//                    {
//                        ++cnt;
//                        printf("\t(%d %d) is less than s\n",i,j);
//
//
//                    }
//                    if(t[j]<s[i-j+1]) is_limit=0;
//                    if(t[j]>s[j-i+1]&&is_limit)
//                    {
//                        is_limit=0;
//                        is_ng=0;
//                    }
                }
            }
            if(hsemt&&cnt==k)
            {
                return true;
            }
            else
            {
                return false;
            }
        }
        t[np+1]='0';
        if(dfs(np+1,sz))
        {
            return true;
        }
        t[np+1]='1';
        if(dfs(np+1,sz))
        {
            return true;
        }
        return false;
    }
    void solve()
    {
        scanf("%d%d",&n,&k);
        scanf("%s",s+1);
        for(int i=n;i<=15;++i)
        {
            if(dfs(0,i))
            {
                printf("%s\n",t+1);
                return ;
            }
        }
        printf("Impossible\n");
    }
}
namespace S456
{
    const int maxn=60;
    int n,k;
    char s[maxn];
    char t[100010];
    int w[maxn];
    int c[maxn];
    int dp[maxn][5000];
    bool p[maxn][5000];
    vector<int> ans;
    void solve()
    {
        ans.clear();
        memset(dp,0,sizeof(dp));
        memset(p,0,sizeof(p));
        scanf("%d%d",&n,&k);
        scanf("%s",t+1);
        k-=(n*(n+1)/2-1);
//        printf("%d\n",k);
        if(k<0)
        {
            printf("Impossible\n");
            return ;
        }
        if(k==0)
        {
            printf("%s\n",t+1);
            return ;
        }
        w[0]=n-1;
        c[0]=1;
        for(int i=1;i<n;++i)
        {
            w[i]=i*(i+1)/2;
            c[i]=i+1;
        }
        for(int i=0;i<=k;++i)
        {
            if(i%(n-1)==0)
            {
                dp[0][i]=k/(n-1);
                p[0][i]=1;
            }
            else
            {
                dp[0][i]=100000;
                p[0][i]=0;
            }
        }
//        for(int j=0;j<=k;++j)
//                {
//
//                    printf("%d ",dp[0][j]);
//                }
//                printf("\n");
        for(int j=1;j<n;++j)
        {
            for(int i=0;i<=k;++i)
            {
                if(i<w[j])
                {
                    dp[j][i]=dp[j-1][i];
                    p[j][i]=0;
                    continue;
                }
                if(dp[j-1][i-w[j]]+c[j]<=dp[j-1][i])
                {
                    dp[j][i]=dp[j][i-w[j]]+c[j];
                    p[j][i]=1;
                }
                else
                {
                    dp[j][i]=dp[j-1][i];
                    p[j][i]=0;
                }
            }
        }
        //printf("%d\n",dp[n][k]);
        if(dp[n-1][k]>=100000)
        {
            printf("Impossible\n");
            return ;
        }
        else
        {
//            for(int i=1;i<n;++i)
//            {
//                for(int j=0;j<=k;++j)
//                {
//
//                    printf("%d ",dp[i][j]);
//                }
//                printf("\n");
//            }
//            printf("\n");
//            return ;
            int i=n-1,j=k;
            while(i>0)
            {
                //printf("%d %d\n",i,j);
                if(p[i][j])
                {
                    ans.push_back(i);
                    j-=w[i];
                }
                else
                {
                    --i;
                }
            }
            printf("%s",t+1);
            for(int k=1;k<=j/(n-1);++k)
            {
                putchar('0');
            }
            for(int k:ans)
            {
                putchar('1');
                for(int g=1;g<=k;++g)
                {
                    putchar('0');
                }
            }
            printf("\n");
        }
    }
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%d%d",&c,&t);
    if(c>=1&&c<=3)
    {
        while(t--)
        {
            S123::solve();
        }
    }
    else if(c>=4&&c<=6)
    {
        while(t--)
        {
            S456::solve();
        }
    }
    else
    {
        while(t--)
        {
            printf("Impossible\n");
        }
    }
    return 0;
}
