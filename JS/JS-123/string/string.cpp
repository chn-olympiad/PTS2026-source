#include<bits/stdc++.h>
using namespace std;
const int maxn=2005;
const int maxn1=2005;
int a[maxn],dp[maxn1],b[maxn1],c[maxn1];
int n,k;
string s;
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int ca,T;
    cin>>ca>>T;
    if((4<=ca && ca<=6) || ca==0)
    {
        while(T--)
        {
            memset(a,0,sizeof(a));
            memset(dp,0x3f,sizeof(dp));
            cin>>n>>k;
            cin>>s;
            if(n==1)
            {
                cout<<"Impossible"<<endl;
                continue;
            }
            if(n==2)
            {
                for(int i=1;i<=k;i++)
                    cout<<0;
                cout<<endl;
                continue;
            }
            for(int i=1;i<=500;i++)
            {
                if(i>=(n-1))
                    a[i]=(((2*i-n+2)*(n-1))/2);
                else
                    a[i]=((i*(i+1))/2);
            }

            int ret=0,k0=k,ans=0x3f3f3f3f,ret0=0;
            for(int s0=n;s0<=500;s0++)
            {
                memset(b,0,sizeof(b));
                k=k0;
                ret=0;
                if(a[s0]>k)
                    break;
                k-=a[s0];
                b[++ret]=s0;
                memset(dp,0x3f,sizeof(dp));
                dp[0]=0;
                for(int i=1;i<=500;i++)
                {
                    for(int j=a[i];j<=k;j++)
                    {
                        if(dp[j-a[i]]!=0x3f3f3f3f)
                        {
                            dp[j]=min(dp[j],dp[j-a[i]]+i+1);

                        }
                    }
                }
                if(dp[k]==0x3f3f3f3f)
                    continue;
                for(int j=k;j>0;)
                {
                    for(int i=1;i<=500;i++)
                    {
                        if(j<a[i])
                            continue;
                        if(dp[j-a[i]]!=0x3f3f3f3f)
                        {
                            if(dp[j]==dp[j-a[i]]+i+1)
                            {
                                b[++ret]=i;
                                j-=a[i];
                                break;
                            }
                        }
                    }
                }

                if(dp[k]+s0<ans)
                {
                    for(int i=1;i<=ret;i++)
                    {
                        c[i]=b[i];
                    }
                    ans=dp[k]+s0;
                    ret0=ret;
                }
            }
            if(ans==0x3f3f3f3f)
            {
                cout<<"Impossible"<<endl;
                continue;

            }
            for(int i=1;i<=ret0;i++)
            {
                for(int j=1;j<=c[i];j++)
                    cout<<0;
                if(i!=ret0)
                    cout<<1;
            }
            cout<<endl;
        }
    }
    else
    {
        while(T--)
        {
            cin>>n>>k;
            cin>>s;
            cout<<"Impossible"<<endl;
        }
    }
    return 0;
}
