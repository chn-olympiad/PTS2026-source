#include<bits/stdc++.h>
#define endl '\n'
#define N 206
#define M 3006
using namespace std;
int _,n,k,ans,f[M],fr[M];
string num,o;
char ch[N];
int calc(int x)
{
    int ret=0;
    for(int i=1;i<n;i++)ret+=max(0,x-i+1);
    return ret;
}
void solve_B()
{
    int st=calc(n);
    if(n==1||st>k)return printf("Impossible\n"),(void)0;
    memset(f,0x3f,sizeof(f));
    memset(fr,0x3f,sizeof(fr));
    for(int i=1;i<=k;i++)
    {
        int low=(i==k?n:1);
        for(int j=low;;j++)
        {
            int now=calc(j);
            if(now>i)break;
            if(now==i) {
                if(f[i]>j)f[i]=j,fr[i]=j;
            }
            else {
                if(f[i]>j+f[i-now]+1)
                    f[i]=j+f[i-now]+1,fr[i]=j;
            }
        }
    }
    if(fr[k]>1e9)return printf("Impossible\n"),(void)0;
    int lef=k;
    while(lef)
    {
        for(int i=1;i<=fr[lef];i++)putchar('0');
        lef-=calc(fr[lef]);
        if(lef)putchar('1');
    } putchar(10);
}
int check(string s,int len)
{
    for(int i=0;i<=len-n;i++)
    {
        string tmp;
        for(int j=i;j<=i+n-1;j++)tmp+=s[j];
        if(tmp==num)return 1;
    } return 0;
}
int get(string s,int len)
{
    int ans=0;
    for(int l=0;l<len;l++)
        for(int r=l;r<len;r++)
    {
        string tmp;
        for(int i=l;i<=r;i++)tmp+=s[i];
        if(tmp<num)ans++;
    } return ans;
}
void dfs(string s,int len)
{
    int g=get(s,len);
    if(len>=ans||len>=15)return;
    if(g>k)return;
    if(g==k&&check(s,len))return ans=len,o=s,(void)0;
    dfs(s+'0',len+1),dfs(s+'1',len+1);
}
void solve()
{
    scanf("%d%d%s",&n,&k,ch+1),ans=2e9,o=num="";
    int fl0=1,fl1=1;
    for(int i=1;i<=n;i++)fl0&=(ch[i]=='0');
    if(fl0)return solve_B();
    for(int i=1;i<=n;i++)num+=ch[i];
    dfs("",0);
    if(o=="")return printf("Impossible\n"),(void)0;
    cout<<o<<endl;
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int T; scanf("%d%d",&_,&T);
    while(T--)solve();
    return 0;
}
