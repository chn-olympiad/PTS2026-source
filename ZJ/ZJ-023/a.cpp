#include<bits/stdc++.h>
using namespace std;
const int N=155;
int c,T;
int n,k;
char s[N];
int a[N],b[N];
int dp[2010][N][N][2];
int to[N][2],val[N][2];
int lst[2010][N][N][2];
int cnt[N];
int tmp[N];
void print_ans(int i,int mx,int v,int op)
{
    if(i==0&&mx==0&&v==0&&op==0) return ;
    print_ans(lst[i][mx][v][op]>>18,lst[i][mx][v][op]>>10&((1<<8)-1),lst[i][mx][v][op]>>2&((1<<8)-1),lst[i][mx][v][op]>>1&1);
    printf("%d",lst[i][mx][v][op]&1);
    return ;
}
int main()
{
    freopen("s.in","r",stdin);
    freopen("a.out","w",stdout);
    scanf("%d%d",&c,&T);
    while(T--)
    {
        scanf("%d%d",&n,&k);
        scanf("%s",s+1);
        for(int i=1;i<=n;i++) a[i]=s[i]-'0';
        for(int i=2;i<=n;i++)
        {
            b[i]=b[i-1];
            while(b[i]&&s[b[i]+1]!=s[i]) b[i]=b[b[i]];
            if(s[b[i]+1]==s[i]) b[i]++;
        }
        for(int i=1;i<=n;i++) cnt[i]=cnt[b[i]]+(i!=n);
        for(int mx=0;mx<=n;mx++)
        {
            for(int c=0;c<=1;c++)
            {
                int now=mx;
                to[mx][c]=0;
                val[mx][c]=0;
                while(now)
                {
                    if(now<n&&s[now+1]-'0'>c) val[mx][c]++;
                    else if(now<n&&s[now+1]-'0'==c) to[mx][c]=max(to[mx][c],now+1);
                    now=b[now];
                }
                if(s[1]-'0'==c) to[mx][c]=max(to[mx][c],1);
                if(s[1]-'0'>c) val[mx][c]++;
            }
        }
        printf("%d\n",val[0][0]);
        memset(dp,0x3f,sizeof(dp));
        dp[0][0][0][0]=0;
        for(int i=0;i<=k;i++)
            for(int mx=n;mx>=0;mx--)
                for(int v=0;v<N;v++)
                    for(int c=0;c<=1;c++)
                        for(int op=0;op<=1;op++)
                            if(dp[i+v+val[mx][c]+cnt[to[mx][c]]][to[mx][c]][v+val[mx][c]][op|(to[mx][c]==n)]>dp[i][mx][v][op]+1)
                            {
                                lst[i+v+val[mx][c]+cnt[to[mx][c]]][to[mx][c]][v+val[mx][c]][op|(to[mx][c]==n)]=i<<18|mx<<10|v<<2|op<<1|c;
                                dp[i+v+val[mx][c]+cnt[to[mx][c]]][to[mx][c]][v+val[mx][c]][op|(to[mx][c]==n)]=dp[i][mx][v][op]+1;
                            }
        bool ansf=0;
        for(int mx=0;mx<=n&&!ansf;mx++)
            for(int v=0;v<N&&!ansf;v++)
                if(dp[k][mx][v][1]<=1000000)
                {
                    printf("%d\n",dp[k][mx][v][1]);
                    print_ans(k,mx,v,1),printf("\n"),ansf=1;
                }
        if(!ansf) printf("Impossible\n");
    }
}