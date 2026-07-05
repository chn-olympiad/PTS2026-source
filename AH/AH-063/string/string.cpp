#include<bits/stdc++.h>
using namespace std;
const int N=210,M=3010;
int n,k,m;
int s[N],h[N];
int dp[N][M];
pair<int,pair<int,int> > p[N][M],kk;
int w[N],v[N];
bool check()
{
	bool ch1=false;
	for(int i=1;i<=m-n+1;i++)
	{
		bool pd=true;
		for(int j=1;j<=n;j++)
			if(s[j]!=h[i+j-1]) {pd=false;break;}
		if(pd) {ch1=true;break;}
	}
	if(!ch1) return false;
	int ans=0;
	for(int i=1;i<=m;i++)
		for(int j=i;j<=m;j++)
		{
			if(ans>k) return false;
			int pd=-1;
			for(int k=i;k<=j;k++)
			{
				if(k-i+1>n) {pd=0;break;}
				if(h[k]<s[k-i+1]) {pd=1;break;}
				if(h[k]>s[k-i+1]) {pd=0;break;}
			}
			if(pd!=-1) {ans+=pd;continue;}
			if(j-i+1<n) ans++;
		}
	if(ans==k) return true;
	return false;
}

bool dfs(int dep)
{
	if(dep>m) return check();
	h[dep]=0;
	if(dfs(dep+1)) return true;
	h[dep]=1;
	if(dfs(dep+1)) return true;
	return false;
}

void write(int x)
{
	if(!x) return;
	if(x<n) {
		putchar('1');
		for(int i=1;i<=x;i++)
			putchar('0');
		return;
	}
	putchar('0');
}

int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>k;
		for(int i=1;i<=n;i++)
		{
			char ch;
			cin>>ch;
			s[i]=ch-'0';
		}
		if(c<=3)
		{
			bool pd=false;
			m=n-1;
			while(m<15)
			{
				m++;
				if(dfs(1)) 
				{
					pd=true;
					for(int i=1;i<=m;i++)
						cout<<h[i];
					puts("");
					break;
				}
			}
			if(!pd) puts("Impossible");
			continue;
		}
		if(c>=4 and c<=6)
		{
			if(n==1) {puts("Impossible");continue;}
			int ans=n*(n+1)/2-1;
			if(ans>k) {puts("Impossible");continue;}
			for(int i=1;i<=n;i++) putchar('0');
			k-=ans;
			memset(dp,0x3f,sizeof(dp));
			w[n]=1,v[n]=n-1;
			for(int i=1;i<n;i++)
			{
				w[i]=i+1;
				v[i]=v[i-1]+i;
			}
			for(int i=1;i<=n;i++) dp[i][0]=0;
			for(int i=1;i<=n;i++)
			{
				for(int j=1;j<=k;j++)
				{
					dp[i][j]=dp[i-1][j];
					p[i][j]=make_pair(0,make_pair(i-1,j));
					if(j>=v[i]) 
						if(dp[i][j-v[i]]+w[i]<dp[i][j]) 
						{
							dp[i][j]=dp[i][j-v[i]]+w[i];
							p[i][j]=make_pair(i,make_pair(i,j-v[i]));
						}
				}
			}
			int x=p[n][k].second.first,y=p[n][k].second.second;
			if(p[n][k].first) write(p[n][k].first);
			while(y!=0)
			{
				write(p[x][y].first);
				kk = p[x][y];
				x=kk.second.first;
				y=kk.second.second;
			}
			puts("");
			continue;
		}
		puts("Impossible");
	}
	return 0;
}
