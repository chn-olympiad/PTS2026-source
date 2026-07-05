# include<bits/stdc++.h>
using namespace std;
char str[201];
int dp1[201][2005];
long long dp2[201][2005];
int str2[16];
long long n,k;
long long cnt(long long l,long long n)
{
    if (l <= n)
    {
        return (l+1)*l/2;
    }
    else
    {
        return l*n+n-(1+n)*n/2;
    }
}

void digui(int ceng)
{
    int m=ceng+1;
    if (m > 4) return ;
    str2[ceng]=0;
    if (m >= n)
    {
        int chk=0;//在子串中
        for (int i=0;i<m-n+1;i++)
        {
            int k=i;
            int j=0;
            for (;j<n;j++)
            {
                if(str[j]-48 != str2[k]) break;
                k++;
            }
            if (j==n)
            {
                chk=1;
                break;
            }
        }
        if (chk)
        {

            int ccnt=0;
            for (int l=1;l<=m;l++) // 枚举子串的长度
            {
                for (int i=0;i+l-1<m;i++)
                {
                    int is=-1;
                    int q=0;
                    for (int j=i;j<=i+l-1;j++)
                    {
                        if (str2[j]+48>str[q]) {is=0;break;}
                        if (str2[j]+48<str[q]) {is=1;break;}
                        q++;
                    }
                    if (is==1 || (is==-1 && l < n)) ccnt++;
                }
            }
            if (ccnt==k)
            {
                for (int i=0;i<m;i++)
                {
                    printf ("%d",str2[i]);
                }
                return ;
            }
        }

    }
    digui(ceng+1);

    str2[ceng]=1;
    if (m >= n)
    {
        int chk=0;//在子串中
        for (int i=0;i<m-n+1;i++)
        {
            int k=i;
            int j=0;
            for (;j<n;j++)
            {
                if(str[j]-48 != str2[k]) break;
                k++;
            }
            if (j==n)
            {
                chk=1;
                break;
            }
        }
        if (chk)
        {
            int ccnt=0;
            for (int l=1;l<=m;l++) // 枚举子串的长度
            {
                for (int i=0;i+l-1<m;i++)
                {
                    //检查子串是否合法
                    int is=-1;
                    int q=0;
                    for (int j=i;j<=i+l-1;j++)
                    {
                        if (str2[j]+48>str[q]) {is=0;break;}
                        if (str2[j]+48<str[q]) {is=1;break;}
                        q++;
                    }
                    if (is==1 || (is==-1 && l < n)) ccnt++;
                }
            }
            if (ccnt==k)
            {
                for (int i=0;i<m;i++)
                {
                    printf ("%d",str2[i]);
                }
                return ;
            }
        }

    }
    digui(ceng+1);
    return ;
}

int main (void)
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,t;
    scanf ("%d %d",&c,&t);
    while (t--)
    {
        scanf ("%lld %lld",&n,&k);
        scanf ("%s",str);
        if (c>=1&&c<=3)
        {
            if (n==1&&str[n-1]=='0')
            {
                printf ("Impossible\n");
                continue;
            }
            digui(0);
        }
        if (c>=4&&c<=6)
        {
            if (n == 1)
            {
                printf ("Impossible\n");
                continue;
            }

            for (int i=0;i<=4;i++) // 第i个0
            {
                //dp1(i,k)第i位有k个符合条件子串是否成立
                //dp2(i,k)分割次数

                //计算整串
                if (cnt(i,n-1) <= k)
                    dp1[i][cnt(i,n-1)]=1;
                for (int j=i;j>=1;j--) // 考虑(j~i)的一段，已经分割,代价+1
                {
                    long long l = (long long)j-i+1;
                    long long s = cnt(l,n-1); // 计算这一段的贡献

                    for (int l=s;l<=k;l++) // 枚举有多少个符合条件的子串
                    {
                        dp1[i][l] = dp1[j-1][l-s];
                        if (dp1[j-1][l-s])
                            dp2[i][l] = min(dp2[j-1][l-s]+1,dp2[i][l]);
                    }
                }

            }

            for (int i=0;i<=4;i++) // 第i个0
            {
                for (int l=1;l<=k;l++) // 枚举有多少个符合条件的子串
                {
                    printf ("%d ",dp1[i][l]);
                }
                printf ("\n");
            }
           printf ("\n");
            for (int i=0;i<=4;i++) // 第i个0
            {
                for (int l=1;l<=k;l++) // 枚举有多少个符合条件的子串
                {
                    printf ("%lld ",dp2[i][l]);
                }
                printf ("\n");
            }

        }

    }
    return 0;
}
