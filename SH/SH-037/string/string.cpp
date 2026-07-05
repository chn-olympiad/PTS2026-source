#include <cstdio>
const int N=210;
const int K=3010;
const int INF=1e9;
int n,k;
char t[N],s[N],ans[N];
int ok_ans=0,ans_len=0;
int check(int now)
{
    if(now<n) return 0;
    int ans1=0;
    for(int i=1;i<=now-n+1;i++)
    {
        int ok=1;
        for(int j=i,k=1;k<=n;j++,k++)
        {
            if(t[j]!=s[k])
            {
                ok=0;break;
            }
        }
        if(ok==1)
        {
            ans1=1;break;
        }
    }
    if(ans1==0) return 0;
    int cnt=0;
    for(int i=1;i<=now;i++)
    {
        for(int j=i;j<=now;j++)
        {
            if(j-i+1>=n)
            {
                int xiao=0;
                for(int k=i,l=1;l<=n;k++,l++)
                {
                    if(t[k]<s[l])
                    {
                        xiao=1;break;
                    }
                    else if(t[k]>s[l])
                    {
                        xiao=0;break;
                    }
                }
                if(xiao==1)
                {
                    cnt++;
                }
            }
            else
            {
                int da=0;
                for(int k=i,l=1;k<=j;k++,l++)
                {
                    if(t[k]>s[l])
                    {
                        da=1;break;
                    }
                    else if(t[k]<s[l])
                    {
                        da=0;break;
                    }
                }
                if(da==0)
                {
                    cnt++;
                }
            }
        }
    }
    if(cnt==k) return 1;
    else return 0;
}
void meiJu(int now)
{
    if(now>15) return ;
    if(check(now-1))
    {
        if(ans_len>now-1)
        {
            ok_ans=1;
            ans_len=now-1;
            for(int i=1;i<=now-1;i++)
            {
                ans[i]=t[i];
            }
        }
        return ;
    }

    if(ok_ans==1) return ;
    t[now]='0';
    meiJu(now+1);

    if(ok_ans==1) return ;
    if(now==1)
    {
        int tmp=1;
    }
    t[now]='1';
    meiJu(now+1);
}


int w[K];
int dp[K][2];
struct Pre
{
    int x,y;
};
Pre pre[K][2];
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,T;
    scanf("%d%d",&c,&T);
    if(c>=1 && c<=3)
    {
        while(T--)
        {
            ok_ans=0;
            ans_len=INF;
            scanf("%d%d",&n,&k);
            scanf("%s",s+1);
            meiJu(1);
            if(ok_ans==1)
            {
                for(int i=1;i<=ans_len;i++)
                {
                    putchar(ans[i]);
                }
                putchar('\n');
            }
            else
            {
                printf("Impossible\n");
            }
        }
    }
    else if(c>=4 && c<=6)
    {
        while(T--)
        {
            scanf("%d%d",&n,&k);
            scanf("%s",s+1);
            for(int i=1;i<n;i++)
            {
                w[i]=i*(i+1)/2;
            }
            int cnt=0;
            for(cnt=n;;cnt++)
            {
                w[cnt]=cnt*(n-1)-(n-2)*(n-1)/2;
                if(w[cnt]>k) break;
            }
            cnt--;
            dp[0][0]=0;
            dp[0][1]=INF;
            for(int i=1;i<=k;i++)
            {
                dp[i][0]=dp[i][1]=INF;
            }
            for(int i=1;i<=cnt;i++)
            {
                for(int j=w[i];j<=k;j++)
                {
                    if(i<n)
                    {
                        if(dp[j][0]>dp[j-w[i]][0]+i+1)
                        {
                            dp[j][0]=dp[j-w[i]][0]+i+1;
                            pre[j][0]=(Pre){i,0};
                        }
                    }
                    else
                    {
                        if(dp[j][1]>dp[j-w[i]][0]+i+1)
                        {
                            dp[j][1]=dp[j-w[i]][0]+i+1;
                            pre[j][1]=(Pre){i,0};
                        }
                        if(dp[j][1]>dp[j-w[i]][1]+i+1)
                        {
                            dp[j][1]=dp[j-w[i]][1]+i+1;
                            pre[j][1]=(Pre){i,1};
                        }
                    }
                }
            }
            if(dp[k][1]!=INF)
            {
                int i=k,j=1;
                int tmpi=0,tmpj=0;
                int start=1;
                while(i!=0)
                {
                    if(start==0)
                    {
                        putchar('1');
                    }
                    else start=0;
                    for(int tmpfor=1;tmpfor<=pre[i][j].x;tmpfor++)
                    {
                        putchar('0');
                    }
                    tmpi=i-w[pre[i][j].x];
                    tmpj=pre[i][j].y;
                    i=tmpi;j=tmpj;
                }
                putchar('\n');
            }
            else
            {
                printf("Impossible\n");
            }
        }
    }
    else if(c>=7 && c<=9)
    {
        while(T--)
        {
            scanf("%d%d",&n,&k);
            scanf("%s",s+1);
            int ok_ans=0;
            for(int i=1;;i++)
            {
                int cnt=i*(i+1)/2;
                if(cnt>k)
                {
                    int end_pos=i-(cnt-k)+1;
                    int start_pos=end_pos-n+1;
                    for(int j=1;j<=i;j++)
                    {
                        if(start_pos<=j && j<=end_pos)
                        {
                            putchar('1');
                        }
                        else
                        {
                            putchar('0');
                        }
                    }
                    putchar('\n');
                    ok_ans=1;
                    break;
                }
            }
            if(ok_ans==0)
            {
                printf("Impossible\n");
            }
        }
    }
    fclose(stdin);fclose(stdout);
    return 0;
}
