#include<iostream>
using namespace std;
int n,m,a[251],b[251];
int op[251],flag,now[800];
bool check()
{
    int l = 300,r = 300+n-1;
    for(int i = l;i <= r;i++) now[i] = a[i-l+1];
    for(int i = 1;i <= n-m;i++)
    {
        if(op[i] == 1)
        {
            now[r+1] = now[l]^now[l+1];
            now[l] = now[l+1] = 0;
            l += 2; r += 1;
        }
        if(op[i] == 2)
        {
            now[l-1] = now[r]^now[r-1];
            now[r] = now[r-1] = 0;
            r -= 2; l -= 1;
        }
    }
    for(int i = l;i <= r;i++)
        if(now[i] != b[i-l+1]) return 0;
    return 1;
}
void dfs(int x)
{
    if(x > n-m)
    {
        if(check()) flag = 1;
        return;
    }
    op[x] = 1; dfs(x+1);
    if(flag) return;
    op[x] = 2; dfs(x+1);
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int C,T; scanf("%d%d",&C,&T);
    while(T--)
    {
        scanf("%d%d",&n,&m);
        for(int i = 1;i <= n;i++) scanf("%d",&a[i]);
        for(int i = 1;i <= m;i++) scanf("%d",&b[i]);
        if(C <= 2)
        {
            flag = 0; dfs(1);
            if(flag)
            {
                puts("Yes");
                for(int i = 1;i <= n-m;i++) printf("%d ",op[i]);
                puts("");
            }
            else puts("No");
        }
        if(C == 3)
        {
            int xors = 0;
            for(int i = 1;i <= n;i++) xors ^= a[i];
            if(xors == b[1])
            {
                puts("Yes");
                for(int i = 1;i < n;i++) printf("1 ");
                puts("");
            }
            else puts("No");
        }
    }
    return 0;
}
