#include<bits/stdc++.h>
#define int long long 
#define pii pair <int ,int >
const int N=200,M=3000,inf=1e15;
using namespace std;
int c,t,n,k;
string s,str;
bool a[N+5],b[N+5];
int p[N+5],num[N+5];
pii dp[N+5][M+5];
void ckmin(pii &x,int k,int u)
{
    if(k<x.first) x=((pii){k,u});
}
void solve()
{
    dp[0][0].first=0;
    for(int i=0;i<=N;i++)
        for(int j=1;j<=M;j++)
            dp[i][j].first=inf;
    for(int i=1;i<=N;i++)
        for(int j=0;j<=M;j++)
        {
            for(int x=0;x*p[i]<=j;x++)
                ckmin(dp[i][j],dp[i-1][j-x*p[i]].first+x*(1+i),x);
            ckmin(dp[i][j],dp[i-1][j].first,0);
        }
    while(t--)
    {
        cin>>n>>k>>s;pii ans;ans.first=inf;
        if(n==1) {if(!k) cout<<s<<"\n";else cout<<"Impossible\n";continue;}
        if(k<p[n-1]+(n-1)) {cout<<"Impossible\n";continue;}k-=p[n-1]+(n-1);
        for(int j=0;j<=k;j++) if((k-j)%(n-1)==0) ckmin(ans,dp[n-1][j].first+(k-j)/(n-1),j);int cur=ans.second;
        for(int i=n-1;i>=1;i--) num[i]+=dp[i][cur].second,cur-=dp[i][cur].second*p[i];
        cout<<s;
        for(int i=1;i<=(k-ans.second)/(n-1);i++) cout<<0;
        for(int i=n-1;i>=1;i--)
            while(num[i])
            {
                cout<<1;
                for(int j=1;j<=i;j++) cout<<0;
                num[i]--;
            }cout<<"\n";
        for(int i=1;i<=n;i++) num[i]=0;
    }
}
void solve1()
{
    while(t--)
    {
        cin>>n>>k>>s;int flag=0;
        for(int len=n;len<=15;len++)
        {
            for(int x=0;x<(1<<(15-n));x++)
            {
                for(int y=1;y<=len-n;y++) a[y]=(x>>(y-1))&1;
                for(int j=1;j<=len-n+1;j++)
                {
                    int tot=1,now=0;
                    for(int y=1;y<j;y++,tot++) b[y]=a[tot];
                    for(int y=j;y<j+n;y++) b[y]=s[y-j]-'0';
                    for(int y=j+n;y<=len;y++,tot++) b[y]=a[tot];
                    for(int l=1;l<=len;l++)
                    {
                        str="";
                        for(int r=l;r<=len;r++)
                        {
                            str+=(char){b[r]+'0'};
                            if(str<s) now++;
                            if(now>k) break;
                        }
                    }
                    if(now==k) 
                    {
                        for(int i=1;i<=len;i++) cout<<b[i];cout<<"\n";
                        flag=1;break;
                    }
                }
                if(flag) break;
            }
            if(flag) break;
        }
        if(!flag) cout<<"Impossible\n"; 
    }
}
signed main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    for(int i=1;i<=N;i++) p[i]=p[i-1]+i;
    if(c<=3)  solve1();
    else if((c>=4&&c<=6)) solve();
}