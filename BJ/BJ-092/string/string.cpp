#include<bits/stdc++.h>
using namespace std;
#define int long long 
typedef pair<int,int> PII;
const int N=3010;
int a[N],b[N],c[N];
int dp[N][N];
PII fm[N][N];
int n,k,m,fg;
void dfs(int l)
{
	if(fg) return;
	if(l==m+1)
	{
		int ff=0;
		for(int i=1;i<=m-n+1;i++)
		{
			int ok=1;
			for(int j=1;j<=n;j++)
				if(a[j]!=b[i+j-1])
				{
					ok=0;
					break;
				}
			if(ok)
			{
				ff=1;
				break;
			}
		}
		if(!ff) return;
		int ans=0;
		for(int i=1;i<=m;i++)
		{
			int sm=0,ok=1;
			for(int j=i;j<=m;j++)
			{
				int x=b[j],y=a[j-i+1];
				if(x>y) ok=0;
				if(x<y&&ok) sm=1;
				if(sm||(ok&&j-i+1<n)) ans++;
			}
		}
		if(ans==k)
		{
			fg=1;
			for(int i=1;i<=m;i++) cout<<b[i];
			cout<<'\n';
		}
		return;
	}
	b[l]=0;
	dfs(l+1);
	b[l]=1;
	dfs(l+1);
}
int f(int x)
{
	if(x<n) return x*(x+1)/2;
	return (x+x-n+2)*(n-1)/2;
}
void gf(int i,int j)
{
	if(!i) return;
	PII t=fm[i][j];
	for(int i=1;i<=t.second;i++)
		cout<<0;
	if(i>1) cout<<1;
	gf(i-1,t.first);
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int id,T;
	cin>>id>>T;
	while(T--)
	{
		cin>>n>>k;
		for(int i=1;i<=n;i++)
		{
			char c;
			cin>>c;
			a[i]=c-'0';
		}
		if(id<=3)
		{
			fg=0;
			for(int i=n;i<=15;i++)
			{
				m=i;
				dfs(1);
				if(fg) break;
			}
			if(!fg) cout<<"Impossible\n";
			continue;
		}
		if(id>=4&&id<=6)
		{
			if(n*(n+1)/2-1>k)
			{
				cout<<"Impossible\n";
				continue;
			}
			memset(dp,0x3f,sizeof(dp));
			dp[0][0]=0;
			for(int i=0;i<sqrt(k);i++)
			{
				for(int j=0;j<k;j++)
				{
					if(dp[i][j]>k) continue;
					int l=1;
					if(!i) l=n;
					for(int x=l;f(x)+j<=k;x++)
					{
						if(dp[i+1][j+f(x)]>dp[i][j]+x+1)
						{
							dp[i+1][j+f(x)]=dp[i][j]+x+1;
							fm[i+1][j+f(x)]={j,x};
						}
					}
				}
			}
			fg=0;
			int p=1;
			for(int i=1;i<=k;i++)
				if(dp[i][k]<dp[p][k]) p=i; 
			if(dp[p][k]<=k) gf(p,k),cout<<'\n';
			else cout<<"Impossible\n";
			continue;
		}
	}
	return 0;
}
