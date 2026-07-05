#include<bits/stdc++.h>
using namespace std;
const int maxn=3005;
int c,t,n,k;
string s;
int a[maxn],b[maxn],f[maxn],dp[maxn],p[maxn];
inline bool check1(int l,int r)
{
    if(r-l+1!=n) return 0;
    for(int i=l;i<=r;i++)
        if(b[i]!=a[i-l+1])
            return 0;
    return 1;
}
inline bool check2(int l,int r)
{
    for(int i=1;i<=min(n,r-l+1);i++)
        if(b[i+l-1]<a[i])
            return 1;
        else if(b[i+l-1]>a[i])
            return 0;
    return r-l+1<n;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    while(t--)
    {
        cin>>n>>k>>s;
        if(4<=c && c<=6)
        {
            for(int i=1;i<=1000;i++)
                for(int j=1;j<n && i-j+1>=0;j++)
                    f[i]+=(i-j+1);
        }
        for(int i=1;i<=n;i++)
            a[i]=s[i-1]-'0';
        if(c<=3)/////////////////////
        {
            bool p=0;
            for(int i=1;i<=15;i++)
            {
                for(int j=0;j<(1<<i);j++)
                {
                    int f=0,f1=0;
                    for(int k=1;k<=i;k++)
                        b[k]=((j&(1<<(k-1)))>>(k-1));
                    for(int l=1;l<=i;l++)
                        for(int r=l;r<=i;r++)
                        {
                            if(check1(l,r))
                                f=1;
                            if(check2(l,r))
                                f1++;
                        }
                    /*
                    if(i==4 && j==5)
                    {
                        for(int l=1;l<=i;l++)
                            cout<<b[l]<<" ";
                        cout<<"\n";
                        cout<<f<<" "<<f1<<"\n";
                    }
                    */
                    if(f && f1==k)
                    {
                        p=1;
                        for(int k=1;k<=i;k++)
                            cout<<b[k];
                        cout<<"\n";
                        break;
                    }
                }
                if(p) break;
            }
            if(!p) cout<<"Impossible\n";
            continue;
        }
        else
        {
            if(n==1)
            {
                if(k==0) cout<<0<<"\n";
                else cout<<"Impossible\n";
            }
            if(f[n]>k)
            {
                cout<<"Impossible\n";
                continue;
            }
            dp[0]=0;
            for(int i=1;i<=k;i++)
                dp[i]=100000000;
            for(int j=1;j<=1000;j++)
                for(int i=1;i<=k;i++)
                    if(i-f[j]>=0)
                    {
                        if(dp[i-f[j]]+j+1<dp[i])
                        {
                            dp[i]=min(dp[i],dp[i-f[j]]+j+1);
                            p[i]=j;
                        }
                    }
            //for(int i=1;i<=10;i++)
            //    cout<<dp[i]<<"\n";
            int ans=100000000;
            for(int i=1;i<=1000 && f[i]<=k;i++)
                ans=min(ans,dp[k-f[i]]+f[i]);
            if(ans==100000000) cout<<"Impossible\n";
            else
            {
                for(int i=1;i<=1000 && f[i]<=k;i++)
                    if(dp[k-f[i]]+f[i]==ans)
                    {
                        //cout<<i<<"\n";
                        for(int j=1;j<=f[i];j++)
                            cout<<0;
                        int tot=k-f[i];
                        while(tot)
                        {
                            cout<<1;
                            for(int j=1;j<=f[p[tot]];j++)
                                cout<<0;
                            tot-=f[p[tot]];
                        }
                        cout<<"\n";
                        break;
                    }
            }
        }
    }
    return 0;
}
