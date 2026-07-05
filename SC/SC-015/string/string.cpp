#include<bits/stdc++.h>
using namespace std;
const int N=3005;
int dp[N],w[N],n,k,ID,T,pre[N],f[N],p[N];
char s[N];
int read()
{
	int x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
void solve0()
{
	if(n==1) return printf("Impossible\n"),void();
	for(int x=1;x<=max(n,k);x++)
	{
		w[x]=0;
		for(int i=1;i<n;i++) w[x]+=max(0,x-i+1);
	}
	if(k<w[n]) return printf("Impossible\n"),void();
	for(int i=1;i<=k;i++) dp[i]=0x3f3f3f3f;
	for(int i=n;i<=k;i++) if(w[i]<=k&&i<dp[w[i]]) dp[w[i]]=i,pre[w[i]]=i;
	for(int i=1;i<=k;i++)
	{
		for(int j=1;j<=k;j++) 
		{
			if(i+w[j]>k) break;
			if(dp[i]+j+1<dp[i+w[j]]) dp[i+w[j]]=dp[i]+j+1,pre[i+w[j]]=j;
		}
	}
	int x=k;
	while(x>0)
	{
		for(int i=1;i<=pre[x];i++) putchar('0');
		x-=w[pre[x]];
		if(x>0) putchar('1');
	}
	putchar('\n');
}
bool check0()
{
	for(int i=1;i<=n;i++) if(s[i]!='0') return false;
	return true;
}
int cmp()
{
	for(int i=n;i<=15;i++)
	{
		bool fl=1;
		for(int j=1;j<=n;j++) fl&=(p[i-j+1]==s[n-j+1]-'0');
		if(fl) return i;
	}
	return -1;
}
int calc(int l,int r)
{
	for(int i=l;i<=r;i++)
	{
		int w=s[i-l+1]-'0';
		if(p[i]<w) return 1;
		if(p[i]>w) return 0;
		if(i-l+1>=n) return 0;
	}
	if(r-l+1<n) return 1;
	return 0;
}
int check(int x)
{
	int num=0;
	for(int r=1;r<=x;r++)
	{
		for(int l=1;l<=r;l++) 
		{
			num+=calc(l,r);
			if(num>k) return -1;
		}
	}
	if(num==k) return x;
	for(int r=x+1;r<=15;r++)
	{
		for(int l=1;l<=r;l++) 
		{
			num+=calc(l,r);
			if(num>k) return -1;
		}
		if(num==k) return r;
	}
	return -1;
}
void solve1()
{
	int res=0x3f3f3f3f,pos=0;
	for(int i=0;i<f[15];i++)
	{
		for(int j=1;j<=15;j++) p[j]=(bool)(i&f[j-1]);
		int x=cmp();
		if(x==-1) continue;
		int p=check(x);
		if(p!=-1&&p<res) res=p,pos=i;
	}
	if(pos)
	{
		for(int j=1;j<=15;j++) p[j]=(bool)(pos&f[j-1]);
		for(int i=1;i<=res;i++) putchar(p[i]+'0');
		putchar('\n');
		return;
	}
	printf("Impossible\n");
}
void solve()
{
	n=read(),k=read();
	scanf("%s",s+1);
	if(check0()) return solve0();
	if(ID>=1&&ID<=3) return solve1();
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	f[0]=1;
	for(int i=1;i<=15;i++) f[i]=f[i-1]*2;
	ID=read(),T=read();
	while(T--) solve();
	return 0;
}
