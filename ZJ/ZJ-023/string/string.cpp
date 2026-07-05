#include<bits/stdc++.h>
using namespace std;
const int N=55;
int c,T;
int n,k;
char ch[N];
int a[N];
int now[N];
int cmp(int l,int r)
{
    for(int i=l;i<=min(l+n-1,r);i++) if(now[i]!=a[i-l+1]) return now[i]<a[i-l+1];
    if(r-l+1!=n) return r-l+1<n;
    return 2;
}
int dp[2010][2];
int lst[2010][2];
int val[2010];
void print_ans(int k,int op,bool fir)
{
    if(k==0) return ;
    print_ans(k-val[lst[k][op]>>1],lst[k][op]&1,0);
    for(int i=1;i<(lst[k][op]>>1);i++) printf("0");
    if(!fir) printf("1");
    return ;
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%d%d",&c,&T);
    while(T--)
    {
        scanf("%d%d",&n,&k);
        scanf("%s",ch+1);
        for(int i=1;i<=n;i++) a[i]=ch[i]-'0';
        if(c<=3)
        {
            bool ansf=0;
            for(int len=n;len<=15&&!ansf;len++)
            {
                for(int s=0;s<(1<<15);s++)
                {
                    for(int i=1;i<=len;i++) now[i]=s>>(i-1)&1;
                    int cnt=0,f=0;
                    for(int l=1;l<=len;l++) for(int r=l;r<=len;r++)
                    {
                        int now=cmp(l,r);
                        if(now==1) cnt++;
                        if(now==2) f=1;
                    }
                    if(f&&cnt==k)
                    {
                        ansf=1;
                        for(int i=1;i<=len;i++) printf("%d",now[i]);
                        printf("\n");
                        break;
                    }
                }
            }
            if(!ansf) printf("Impossible\n");
        }
        else if(c<=6)
        {
            for(int i=1;i<=k+1;i++) val[i]=val[i-1]+min(i-1,n-1);
            memset(dp,0x3f,sizeof(dp));
            dp[0][0]=0;
            for(int i=0;i<k;i++)
                for(int j=2;j<=k+1&&i+val[j]<=k;j++)
                    for(int c=0;c<=1;c++)
                        if(dp[i+val[j]][c|(j>n)]>dp[i][c]+j) dp[i+val[j]][c|(j>n)]=dp[i][c]+j,lst[i+val[j]][c|(j>n)]=j<<1|c;
            if(dp[k][1]<=1000000) print_ans(k,1,1),printf("\n");
            else printf("Impossible\n");
        }
    }
}