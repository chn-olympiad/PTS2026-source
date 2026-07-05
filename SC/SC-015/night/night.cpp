#include<bits/stdc++.h>
using namespace std;
const int N=500+5;
#define int long long
int n,m,a[N],b[N],pre[N],dp[N][N],las[N][N],to[N];
vector<int> ans;
int read()
{
	int x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
int check(int A,int B,int C)
{
	ans.clear();
	while(A>1||B>1)
	{
		if(A>1) 
		{
			while(A>1)ans.push_back(1),A-=2,B++;
		}
		else if(B>1) 
		{
			while(B>1) ans.push_back(2),B-=2,A++;
		}
	}
	if(A==1&&B==1) return 2;
	int D=0;
	if(A) D=C,C=0;
	while(C>1||D>1)
	{
		if(C>1) 
		{
			while(C>1)ans.push_back(1),C-=2,D++;
		}
		else if(D>1) 
		{
			while(D>1) ans.push_back(2),D-=2,C++;
		}
	}
	if(C==1&&D==1) return 2;
	if(C==1) return 0;
	return 1;
}
void solve2()
{
	for(int l=0;l<=n;l++)
	{//[1,l] [l+1,r] [r+1,n]
		for(int r=l;r<=n;r++)
		{
			int w1=pre[l]^pre[n]^pre[r],w2=pre[r]^pre[l];
			int k=check(l,n-r,r-l);
			if(k==0&&w2==b[1]&&w1==b[2])
			{
				printf("Yes\n");
				for(auto x:ans) printf("%lld ",x);
				putchar('\n');
				return;
			}
			if(k==1&&w1==b[1]&&w2==b[2])
			{
				printf("Yes\n");
				for(auto x:ans) printf("%lld ",x);
				putchar('\n');
				return;
			}
		}
	}
	printf("No\n");
}
bool dfs(int n,int f[])
{
	if(n==m)
	{
		bool fl=1;
		for(int i=1;i<=m;i++) fl&=(f[i]==b[i]);
		if(fl) 
		{
			printf("Yes\n");
			for(auto x:ans) printf("%lld ",x);
			putchar('\n');
		}
		return fl;
	}
	int k[n+4]={};
	k[1]=f[n]^f[n-1];
	for(int i=2;i<n;i++) k[i]=f[i-1];
	ans.push_back(2);
	if(dfs(n-1,k)) return true;
	ans.pop_back();
	
	k[n-1]=f[1]^f[2];
	for(int i=1;i<n-1;i++) k[i]=f[i+2];
	ans.push_back(1);
	if(dfs(n-1,k)) return true;
	ans.pop_back();
	return false;
}
void solve1()
{
	ans.clear();
	if(!dfs(n,a)) printf("No\n");
}
bool calc(int B)
{
	int A=0;
	while(A>1||B>1)
	{
		if(A>1) 
		{
			B+=A/2,A%=2;
		}
		else if(B>1) 
		{
			A+=B/2,B%=2;
		}
	}
	return A==0;
}
void allput(int x)
{
	int A=0,B=x;
	while(A>1||B>1)
	{
		if(A>1) 
		{
			while(A>1)ans.push_back(1),A-=2,B++;
		}
		else if(B>1) 
		{
			while(B>1) ans.push_back(2),B-=2,A++;
		}
		if(B==0) break;
	}
	to[x]=A;
}
void put(int A)
{
	int B=0;
	while(A>1||B>1)
	{
		if(A>1) 
		{
			while(A>1) ans.push_back(1),A-=2,B++;
		}
		else if(B>1) 
		{
			while(B>1) ans.push_back(2),B-=2,A++;
		}
	}
}
void solve3()
{
	int w0=0,w1=0;
	for(int i=1;i<=n;i++) w0^=a[i];
	for(int i=1;i<=m;i++) w1^=a[i];
	if(w0==w1) 
	{
		printf("Yes\n");
		for(int i=1;i<=n-m;i++) printf("2 ");
		putchar('\n');
	}
	else printf("No\n");
}
void solve()
{
	ans.clear();
	n=read(),m=read();
	for(int i=1;i<=n;i++) a[i]=read(),pre[i]=pre[i-1]^a[i];
	for(int i=1;i<=m;i++) b[i]=read();
	if(m==1) return solve3();
	if(n<=16) return solve1();
	if(m==2) return solve2();
	
	int st=1;
	for(int i=1;i<=m;st=i,i++) if(a[i]!=b[i]) break;
	dp[st][st]=1;
	for(int i=st;i<=n;i++)
	{
		for(int k=st;k<m;k++)
		{
			if(!dp[i][k]) continue;
			for(int j=i+2;j<=n;j++) 
			{
				if((pre[j]^pre[i])==b[k+1]&&calc(j-i)) dp[j][k+1]|=dp[i][k],las[j][k+1]=i;
			}
		}
	}
	if(dp[n][m]) 
	{
		printf("Yes\n");
		ans.clear();
		int p=m,x=n;
		vector<int> tmp;
		while(p>3) tmp.push_back(x-las[x][p]),x=las[x][p],p--;
		
		for(int i=0;i<tmp.size();i++) allput(tmp[i]);
		for(int i=tmp.size()-1;i>=0;i--) put(to[tmp[i]]);
		for(auto x:ans) printf("%lld ",x);
		putchar('\n');
	}
	else printf("No\n");
	
	for(int i=1;i<=n;i++)
	{
		for(int j=1;j<=m;j++) las[i][j]=dp[i][j]=0;
	}
}
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int ID=read(),T=read();
	while(T--) solve();
	return 0;
}
