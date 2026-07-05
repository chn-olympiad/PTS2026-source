#include <iostream>
using namespace std;
int cid,T;
int n,k;
int len,id;
char s[2005],t[5005],ans[5005];

void dfs(int x)
{
    int cnt=0;
    bool check=false;
    for(int l=1;l<=x-1;l++)
    {
        bool tag=false;
        for(int r=l;r<=x-1;r++)
        {
            if(r-l+1<=n&&tag==false&&t[r]>s[r-l+1]) break;
            if(r-l+1<=n&&t[r]<s[r-l+1]) tag=true;
            if(tag==false&&r-l+1<n) cnt++;
            if(tag) cnt++;
            if(tag==false&&r-l+1>=n)
            {
                check=true;
                break;
            }
        }
        /*if(x-1==4&&t[1]=='0'&&t[2]=='1'&&t[3]=='0'&&t[4]=='1')
        {
            cout<<cnt<<endl;
        }*/
    }
    if(check==true&&cnt==k&&x-1<len)
    {
        len=x-1;
        for(int i=1;i<=len;i++) ans[i]=t[i];
    }
    if(x>15) return;
    t[x]='0';
    dfs(x+1);
    t[x]='1';
    dfs(x+1);
}
void work()
{
    len=2e9;
    dfs(1);
    if(len==2e9) cout<<"Impossible"<<endl;
    else
    {
        for(int i=1;i<=len;i++) cout<<ans[i];
        cout<<endl;
    }
}
int cur=0;
int val[3005],w[3005];
int dp[3005],pre[3005];
void work2()
{
    if(n==1||n>k)
    {
        cout<<"Impossible"<<endl;
        return;
    }
    cur=0;
    for(int i=1;i<=n-2;i++)
    {
        if((i+1)*i/2>k) break;
        cur++;
        val[cur]=(i+1)*i/2;
        w[cur]=i+1;
    }
    dp[0]=0;
    for(int i=1;i<=k;i++) dp[i]=2e9;
    for(int i=1;i<=k;i++)
    {
        for(int j=1;j<=cur;j++)
        {
            if(i-val[j]<0) break;
            if(dp[i]>dp[i-val[j]]+w[j])
            {
                pre[i]=j;
                dp[i]=dp[i-val[j]]+w[j];
            }
        }
    }
    len=2e9,id=0;
    for(int i=n;i<=k;i++)
    {
        int tmp=(i-n+2)*(n-1)+(1+n-2)*(n-2)/2;
        if(tmp>k) break;
        if(dp[k-tmp]>=2e9) break;
        if(len>i+dp[k-tmp])
        {
            id=i,len=i+dp[k-tmp];
        }
    }
    if(len==2e9)
    {
        cout<<"Impossible"<<endl;
        return;
    }
    int tmp=(id-n+2)*(n-1)+(1+n-2)*(n-2)/2;
    int pos=k-tmp;
    while(pos!=0)
    {
        for(int i=1;i<=pre[pos];i++) cout<<'0';
        cout<<'1';
        pos=pos-val[pre[pos]];
    }
    for(int i=1;i<=id;i++) cout<<'0';
    cout<<endl;
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>cid>>T;
    while(T--)
    {
        cin>>n>>k;
        for(int i=1;i<=n;i++) cin>>s[i];
        if(cid<=3)
        {
            work();
            continue;
        }
        if(cid<=6)
        {
            work2();
            continue;
        }
    }
    return 0;
}
