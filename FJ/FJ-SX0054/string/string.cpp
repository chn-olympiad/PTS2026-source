#include<bits/stdc++.h>
#define inf 100000000
using namespace std;
long long id,t,n,k,sum,cnt,dp[5010][60],mnp,mnn;
long long flag,a[20],ck1[20],/*len1,ck2[20],len2,*/ls,sv,pt;
char s[5010];
/*inline bool check()
{
    for(int i=1;i<=min(len1,len2);i++)
        if(ck1[i]<ck2[i])
            return 0;
        else if(ck1[i]>ck2[i])
            return 1;
    return len1>len2;
}*/
int main()
{
    ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>id>>t;
    if(1<=id && id<=3)
    {
        while(t--)
        {
            cin>>n>>k;
            cin>>s;
            flag=0;
            for(int i=1;i<=n;i++)
                ck1[i]=s[i-1]-'0';
            for(int i=1;i<=15;i++)
            {
                for(int j=0;j<(1<<i);j++)
                {
                    ls=j;
                    for(int l=1;l<=i;l++)
                        a[l]=ls&1,ls>>=1;
                    cnt=0;
                    for(int l1=1;l1<=n;l1++)
                        for(int l2=1;l2<=i;l2++)
                        {
                            if(cnt>k)break;
                            pt=0;
                            while(l1+pt<=n && l2+pt<=i)
                            {
                                if(ck1[l1+pt]<a[l2+pt])
                                    break;
                                if(ck1[l1+pt]>a[l2+pt])
                                {
                                    cnt+=i-l2-pt+1;
                                    break;
                                }
                                ++pt;
                            }
                        }
                    /*for(len2=1;len2<=i;len2++)
                    {
                        if(cnt>k)break;
                        for(int l=1;l<=n-len2+1;l++)
                        {
                            for(int m=1;m<=len2;m++)
                                ck2[m]=a[l+m-1];
                            cnt+=check();
                            if(cnt>k)break;
                        }
                    }*/
                    if(cnt==k)
                    {
                        for(int l=1;i<=i;l++)
                            cout<<a[l];
                        cout<<'\n';
                        flag=1;
                    }
                    if(flag)break;
                }
                if(flag)break;
            }
        }
    }
    if(4<=id && id<=6)
    {
        while(t--)
        {
            cin>>n>>k;
            cin>>s;
            if(k<n*(n+1)/2-1)
            {
                cout<<"Impossible\n";
                continue;
            }
            cnt=n-1;
            for(int i=0;i<=k;i++)for(int j=0;j<=n;j++)dp[i][j]=inf;
            dp[0][0]=0;
            for(int j=1;j<n;j++)
                dp[j*(j+1)/2][j]=j;
            dp[n*(n+1)/2-1][n]=n;
            for(int i=n*(n+1)/2;i<=k;i++)
            {
                for(int j=1;j<=n;j++)
                    if(i>=j)
                    {
                        if(j==n)
                            dp[i][j]=min(dp[i-j+1][j-1]+1,dp[i-n+1][j]+1);
                        else
                            dp[i][j]=dp[i-j][j-1]+1;
                    }
                for(int j=1;j<=n;j++)
                    dp[i][0]=min(dp[i][0],dp[i][j]+1);
            }
            mnn=inf;
            for(int i=1;i<=n;i++)
                if(dp[k][i]<mnn)
                    mnn=dp[k][i],mnp=i;
            while(k)
            {
                if(mnp==0)
                {
                    for(int i=1;i<=n;i++)
                        if(dp[k][i]+1==dp[k][mnp])
                        {
                            cout<<1;
                            mnp=i;
                            break;
                        }
                }
                if(mnp==n && dp[k-mnp+1][mnp]+1==dp[k][mnp])
                {
                    cout<<0;
                    k-=mnp-1;
                    continue;
                }
                if(mnp==n && dp[k-mnp+1][mnp-1]+1==dp[k][mnp])
                {
                    cout<<0;
                    k-=mnp-1;
                    --mnp;
                    continue;
                }
                if(mnp!=n && dp[k-mnp][mnp-1]+1==dp[k][mnp])
                {
                    cout<<0;
                    k-=mnp;
                    --mnp;
                    continue;
                }
            }
            cout<<'\n';
            /*while(k)
            {
                if(k>=(n-1))
                    cout<<0,k-=n-1;
                else
                {
                    ++cnt;
                    if(k>=cnt)
                        cout<<0,k-=cnt;
                    else
                        cnt=1,cout<<10,k-=cnt;
                }
            }*/
        }
    }
    if(7<=id && id<=9)
    {
        while(t--)
        {
            cin>>n>>k;
            cin>>s;
            if(k<n*(n+1)/2-1)
            {
                cout<<"Impossible\n";
                continue;
            }
            cout<<"0\n";
        }
    }
}
/*
这个部分分好像很好拿。
苦战 50min 想特殊性质大败而归。
那我总不可能去 T3 吧。
不是啊为什么每次只 +1 最后不能得到答案啊。
不是肯定有解的吗这个 B 性质。
再磕一会。
哦我草看漏题了。
开考 105min 开打 T2！
劣势在我！
240min 了。
我居然打了这么久嘛？
如此成绩，如何省选！
哎我在干嘛来着？
我好像想出来了。
没时间了！再打个部分分就离场！
30pts 就算赢！
本来就没打算好好打！
能打出这么多，我真强！
*/
