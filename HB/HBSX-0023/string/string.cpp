#include <bits/stdc++.h>
using namespace std;

namespace powpow
{
    constexpr int N = 20;
    char nl[N],tl[N];
    int n,k;

    bool check(int x,int len)
    {
        for(int i = 0;i < len;i++)
            tl[i] = bool(x & 1 << i) + '0';
        tl[len] = '\0';
        int cnt = 0;
        bool sam = false;
        for(int l = 0;l < len;l++)
            for(int r = l;r < len;r++)
            {
                bool flag = (r - l + 1) < n;
                for(int k = l;k <= r && k <= l + n - 1;k++)
                {
                    if(nl[k - l] != tl[k])
                    {
                        flag = tl[k] < nl[k - l];
                        break;
                    }
                }
                if(flag) cnt++;
                if(r - l + 1 == n)
                {
                    flag = true;
                    for(int k = l;k <= r;k++)
                        flag = flag && tl[k] == nl[k - l];
                    if(flag) sam = true;
                }
            }
        if(sam && cnt == k)
        {
            printf("%s\n",tl);
            return true;
        }
        return false;
    }

    void solve()
    {
        scanf("%d %d",&n,&k);
        scanf("%s",nl);
        int len = strlen(nl);
        assert(len == n);
        for(int i = len;i <= 15;i++)
        {
            for(int j = 0;j < (1 << i);j++)
            {
                if(check(j,i))
                    return;
            }
        }
        printf("Impossible\n");
    }
}

namespace all0
{
    constexpr int N = 50,K = 2010,INF = 1e9;
    int n,k;
    char nl[K];
    pair <int,int> ans[K];

    int cal(int x)
    {
        if(x < n) return x * (x + 1) / 2;
        return n * (n - 1) / 2 + (x - (n - 1)) * (n - 1);
    }

    void solve()
    {
        scanf("%d %d",&n,&k);
        scanf("%s",nl);
        if(n == 1 || n * (n + 1) / 2 - 1 > k)
        {
            printf("Impossible\n");
            return;
        }
        ans[0] = make_pair(0,0);
        for(int i = 1;i < K;i++) ans[i] = make_pair(INF,INF);
        for(int i = n;i <= k;i++)
        {
            for(int j = 1;j <= k;j++)
            {
                if(ans[j].first + 1 >= i) continue;
                int v = j + cal(i - ans[j].first - 1);
                if(v <= k && ans[v].first > i)
                {
                    ans[v] = make_pair(i,j);
                }
            }
            int v = cal(i);
            if(v <= k && ans[v].first > i)
            {
                ans[v] = make_pair(i,0);
            }
        }
        if(ans[k].first == INF)
        {
            printf("Impossible\n");
            return;
        }
        while(ans[k].first)
        {
            auto nxt = ans[ans[k].second];
            // printf("se %d\n",ans[k].second);
            if(nxt.first)
            {
                for(int i = 0;i < ans[k].first - nxt.first - 1;i++)
                    printf("0");
                printf("1");
                k = ans[k].second;
            }
            else
            {
                for(int i = 0;i < ans[k].first;i++)
                    printf("0");
                break;
            }
        }
        printf("\n");
    }
}

int c;

int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int T;
    scanf("%d %d",&c,&T);
    if(c >= 1 && c <= 3)
    {
        while(T--)
            powpow::solve();
    }
    else if(c >= 4 && c <= 6)
    {
        while(T--)
            all0::solve();
    }
    return 0;
}