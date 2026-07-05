#include<bits/stdc++.h>
using namespace std;
int C,T;
int n,k;
int a[205],b[205];
int cl[1005];
int dp[1005][3005];
int frm[1005][3005];
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>C>>T;
    while(T--)
    {
        cin>>n>>k;
        for(int i=1;i<=n;i++)
        {
            char x;
            cin>>x;
            a[i]=x-'0';
        }
        if(C>=1 &&C<=3)
        {
            bool fin=0;
            for(int len=n;len<=15;len++)
            {
                for(int bin=0;bin<(1<<len);bin++)
                {
                    for(int i=1;i<=len;i++)
                    {
                        b[i]=(bin&(1<<(i-1)))!=0;
                    }
                    bool flag=0;
                    for(int i=1;i<=len-n+1;i++)
                    {
                        bool flagg=1;
                        for(int j=i;j<=i+n-1;j++)
                        {
                            if(a[j-i+1]!=b[j])
                            {
                                flagg=0;
                                break;
                            }
                        }
                        if(flagg)
                        {
                            flag=1;
                            break;
                        }
                    }
                    if(!flag)
                        continue;
                    int cnt=0;
                    for(int l=1;l<=len;l++)
                    {
                        for(int r=l;r<=len;r++)
                        {
                            for(int i=l;i<=r;i++)
                            {
                                int po=i-l+1;
                                if(po>n)
                                    break;
                                if(b[i]==1 && a[po]==0)
                                    break;
                                if(b[i]==0 && a[po]==1)
                                {
                                    cnt++;
                                    break;
                                }
                                if(i==r && po<n)
                                {
                                    cnt++;
                                    break;
                                }
                            }
                        }
                    }
                    if(cnt==k)
                    {
                        fin=1;
                        for(int i=1;i<=len;i++)
                        {
                            cout<<b[i];
                        }
                        cout<<"\n";
                        break;
                    }
                }
                if(fin)
                    break;
            }
            if(!fin)
            {
                cout<<"Impossible\n";
            }
        }
        if(C>=4 && C<=6)
        {
            for(int i=1;i<=1000;i++)
            {
                if(i<n)
                    cl[i]=i*(i+1)/2;
                else
                    cl[i]=(i+i-n+2)*(n-1)/2;
            }
            if(cl[n]>k)
            {
                cout<<"Impossible\n";
                continue;
            }
            memset(dp,0x3f,sizeof(dp));
            dp[0][0]=-1;
            for(int i=1;i<=1000;i++)
            {
                for(int j=0;j<=k;j++)
                    dp[i][j]=dp[i-1][j],frm[i][j]=0;
                for(int j=cl[i];j<=k;j++)
                {
                    if(dp[i][j-cl[i]]+i+1<dp[i][j])
                    {
                        frm[i][j]=1;
                        dp[i][j]=min(dp[i][j],dp[i][j-cl[i]]+i+1);
                    }
                }

            }
            int minn=1e9,mind=0;
            for(int i=n;i<=1000;i++)
            {
                if(cl[i]>k)
                    break;
                if(dp[1000][k-cl[i]]+i+1<minn)
                {
                    minn=dp[1000][k-cl[i]]+i+1;
                    mind=i;
                }
            }
            int cui=1000,cuj=k-cl[mind];
            for(int i=1;i<=mind;i++)
                cout<<0;
            while(cui>0)
            {
                if(frm[cui][cuj])
                {
                    cout<<1;
                    for(int i=1;i<=cuj;i++)
                        cout<<0;
                    cuj-=cl[cui];
                }
                else
                    cui--;
            }
            cout<<"\n";
        }
    }
}
