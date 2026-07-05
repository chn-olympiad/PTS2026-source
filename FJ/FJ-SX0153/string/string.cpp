#include<bits/stdc++.h>
using namespace std;
int s[205];
int t[205];
int n,k;
void solve1()
{
    int len;
    for(len=1;len<=15;len++)
    {
        bool bbb=0;
        for(int i=0;i<(1<<len);i++)
        {
            for(int j=1;j<=len;j++) t[j]=((i>>(j-1))&1);
            int ans=0;
            bool son=0;
            for(int l=1;l<=len;l++)
            {
                int j=1;
                for(int r=l;r<=len;r++,j++)
                {
                    if(t[r]<s[j])
                    {
                        ans+=len-r+1;
                        break;
                    }
                    if(t[r]>s[j]) break;
                    if(j==n)
                    {
                        son=1;
                        break;
                    }
                    ans++;
                }
            }
            if(ans==k && son)
            {
                bbb=true;
                break;
            }
        }
        if(bbb) break;
    }
    if(len>15) printf("Impossible\n");
    else 
    {
        for(int i=1;i<=len;i++) printf("%d",t[i]);
        printf("\n");
    }
}
const int inf=1e9;
int f[3005];
int nxt[3005];
int g[3005];
void solve2()
{
    for(int i=0;i<=k;i++) f[i]=inf;
    bool fou=true;
    for(int i=2;;i++)
    {
        int tmp;
        if(i<=n) tmp=i*(i-1)/2;
        else tmp=n*(n-1)/2+(i-n)*(n-1);
        if(tmp>k) break;
        g[i]=tmp;
        if(i>n) fou=false,f[tmp]=i,nxt[tmp]=i;
    }
    if(fou)
    {
        printf("Impossible\n");
        return;
    }
    for(int i=1;i<=min(k,200);i++)
    {
        for(int jj=k;jj>=1;jj--) for(int j=2;j<=n;j++) if(jj>g[j])
        {
            if(f[jj-g[j]]+j<f[jj]) f[jj]=f[jj-g[j]]+j,nxt[jj]=j;
        }
    }
    int x=k;
    while(x)
    {
        if(x<k) printf("1");
        for(int i=1;i<nxt[x];i++) printf("0");
        x-=g[nxt[x]];
    }
    printf("\n");
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int tp,T;
    scanf("%d%d",&tp,&T);
    while(T--)
    {
        scanf("%d%d",&n,&k);
        for(int i=1;i<=n;i++)
        {
            char c;
            cin >> c;
            s[i]=c-'0';
        }
        if(tp>=1 && tp<=3)
        {
            solve1();
            continue;
        }
        if(tp>=4 && tp<=6)
        {
            solve2();
            continue;
        }
    }
    return 0;
}