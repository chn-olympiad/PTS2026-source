#include <bits/stdc++.h>
using namespace std;

int c;

namespace powpow
{
    constexpr int N = 16,B = 64;
    int n,m,nl[N],ml[N],tl[64];
    void solve()
    {
        scanf("%d %d",&n,&m);
        for(int i = 0;i < n;i++)
            scanf("%d",nl + i);
        for(int i = 0;i < m;i++)
            scanf("%d",ml + i);
        for(int i = 0;i < 1 << (n - m);i++)
        {
            int l = 24,r = 24 + n - 1;
            for(int i = 0;i < n;i++)
                tl[i + 24] = nl[i];
            for(int j = 0;j < n - m;j++)
            {
                assert(r - l + 1 == n - j);
                if(i & 1 << j)
                {
                    tl[++r] = tl[l] ^ tl[l + 1];
                    l += 2;
                }
                else
                {
                    tl[--l] = tl[r] ^ tl[r - 1];
                    r -= 2;
                }
            }
            bool flag = true;
            for(int j = 0;j < m;j++)
                flag = flag && tl[l + j] == ml[j];
            if(flag)
            {
                printf("Yes\n");
                for(int j = 0;j < n - m;j++)
                    printf("%d ",(i & 1 << j)?1:2);
                printf("\n");
                return;
            }
        }
        printf("No\n");
    }
}

namespace m1
{
    constexpr int N = 253;
    int n,m;
    void solve()
    {
        scanf("%d %d",&n,&m);
        assert(m == 1);
        int ans = 0,to;
        for(int x,i = 0;i < n;i++)
        {
            scanf("%d",&x);
            ans ^= x;
        }
        scanf("%d",&to);
        if(ans == to)
        {
            printf("Yes\n");
            for(int i = 0;i < n - m;i++)
                printf("1 ");
            printf("\n");
        }
        else printf("No\n");
    }
}

namespace m2
{
    constexpr int N = 253;
    int n,m,nl[N],qx[N],hx[N];
    void solve()
    {
        scanf("%d %d",&n,&m);
        if(m == 1)
        {
            int ans = 0,to;
            for(int x,i = 0;i < n;i++)
            {
                scanf("%d",&x);
                ans ^= x;
            }
            scanf("%d",&to);
            if(ans == to)
            {
                printf("Yes\n");
                for(int i = 0;i < n - m;i++)
                    printf("1 ");
                printf("\n");
            }
            else printf("No\n");
            return;
        }
        for(int i = 1;i <= n;i++)
            scanf("%d",nl + i);
        int v1,v2;
        scanf("%d %d",&v1,&v2);
        qx[0] = hx[n + 1] = 0;
        for(int i = 1;i <= n;i++)
            qx[i] = qx[i - 1] ^ nl[i];
        for(int i = n;i;i--)
            hx[i] = hx[n + 1] ^ nl[i];
        if((v1 ^ v2) != qx[n])
        {
            printf("No\n");
            return;
        }
        for(int l = 1;l <= n;l++)
            for(int r = l;r <= n;r++)
            {
                if((r - l + 1) % 3 == 0) continue;
                int xl = 0,xr = 0;
                int _l = l - 1,_r = n - r;
                if(_l % 3 == 1) xl++;
                else if(_l % 3 == 2) xr++;
                else if(_l > 0) xl++,xr++;
                if(_r % 3 == 1) xr++;
                else if(_r % 3 == 2) xl++;
                else if(_r > 0) xl++,xr++;
                assert(xl <= 2 && xr <= 2);
                if(xl == xr) continue;
                int xv = qx[l - 1] ^ hx[r + 1];
                bool flag = false;
                int t = (r - l + 1) % 3;
                if(xl == 0 && xr == 2 || xl == 1 && xr == 0 || xl == 2 && xr == 1)
                {
                    if(t == 1) flag = xv == v1;
                    else flag = xv == v2;
                }
                else if(t == 1)
                {
                    if(t == 1) flag = xv == v2;
                    else flag = xv == v1;
                }
                if(flag)
                {
                    printf("Yes\n");
                    int llast = l - 1,rlast = n - r;
                    for(int i = 0;i < n - m;i++)
                    {
                        if(llast + rlast >= 2)
                        {
                            if(llast >= 2)
                            {
                                printf("1 ");
                                llast -= 2,rlast++;
                            }
                            else if(rlast >= 2)
                            {
                                printf("2 ");
                                rlast -= 2,llast++;
                            }
                            else assert(false);
                        }
                        else break;
                    }
                    int zl,zr;
                    if(llast) zl = 0,zr = r - l + 1;
                    else zr = 0,zl = r - l + 1;
                    for(int i = 0;i < (r - l + 1) - 1;i++)
                    {
                        if(zr >= 2)
                        {
                            printf("2 ");
                            zr -= 2,zl++;
                        }
                        else if(zl >= 2)
                        {
                            printf("1 ");
                            zl -= 2,zr++;
                        }
                        else assert(false);
                    }
                    printf("\n");
                    return;
                }
            }
        printf("No\n");
    }
}

int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int T;
    scanf("%d %d",&c,&T);
    if(c >= 1 && c <= 2)
    {
        while(T--)
            powpow::solve();
    }
    else if(c == 3)
    {
        while(T--)
            m1::solve();
    }
    else if(c >= 4 && c <= 6)
    {
        while(T--)
            m2::solve();
    }
    return 0;
}