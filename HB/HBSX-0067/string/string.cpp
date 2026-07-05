#include <bits/stdc++.h>
using namespace std;
const int N=205,M=3005;

int c,T,n,k,a[N],ans[N],len;
char s[N];

int check(int l,int r)
{
    int len=min(r-l+1,n);
    for(int i=1;i<=len;i++)
    {
        if(s[i]-'0'<a[i+l-1])
            return 0;
        if(s[i]-'0'>a[i+l-1])
            return 1;
    }
    return r-l+1<n;
}

void dfs(int x)
{
    if(x>n)
    {
        int flag=0;
        for(int i=1;i+n-1<=15;i++)
        {
            flag=1;
            for(int j=1;j<=n;j++)
                if(s[j]-'0'!=a[i+j-1])
                {
                    flag=0;
                    break;
                }
            if(flag)
                break;
        }
        if(flag)
        {
            int cnt=0;
            for(int i=1;i<x;i++)
                for(int j=i;j<x;j++)
                    cnt+=check(i,j);
            if(cnt==k)
            {
                if(x-1<len)
                {
                    len=x-1;
                    for(int i=1;i<x;i++)
                        ans[i]=a[i];
                }
            }
        }
    }
    if(x>15)
        return;
    
    a[x]=0;
    dfs(x+1);
    a[x]=1;
    dfs(x+1);
}

void solve1()
{
    len=2e9;
    dfs(1);
    if(len==2e9)
        printf("Impossible\n");
    else
    {
        for(int i=1;i<=len;i++)
            putchar(ans[i]+'0');
        putchar('\n');
    }
}

int main( void )
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%d%d",&c,&T);
    while(T--)
    {
        scanf("%d%d",&n,&k);
        scanf("%s",s+1);
        if(c<=3)
        {
            solve1();
            continue;
        }
    }

    return 0;
}