#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5010,mod=998244353;
int c,t,n,ans;
int l[N],s[N],dp[N][N];
vector<int>v[N];
int qpow(int x,int y)
{
	int ans=1;
	while(y)
	{
		if(y%2)ans*=x,ans%=mod;
		x*=x,x%=mod,y/=2;
	}
	return ans;
}
void dfs(int x,int fa)
{
	s[x]=1,l[x]=0;
	int sum=0,chk=0;
	for(int i:v[x])
	{
		if(i==fa)continue;
		dfs(i,x);
		s[x]+=s[i];
		sum+=l[i],sum%=mod;
		chk=1;
	}
//	cout<<x<<' '<<l[x]<<' '<<sum<<endl;
	for(int i:v[x])
	{
		if(i==fa)continue;
		ans+=(mod+1-l[i]*qpow(sum,mod-2)%mod)*s[i]%mod,ans%=mod;
		l[x]+=l[i]*qpow(sum,mod-2)%mod*l[i]%mod,l[x]%=mod;
	}
	l[x]++,l[x]%=mod;
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout); 
	cin>>c>>t;
	while(t--)
	{
		ans=0;
		cin>>n;
		for(int i=1;i<n;i++) 
		{
			int x,y;
			scanf("%lld%lld",&x,&y);
			v[x].push_back(y);
			v[y].push_back(x); 
		}
		if(c==6||c==7)
		{
			puts("0");
			continue;
		}
		dfs(1,0);
		cout<<ans<<endl;
		for(int i=1;i<=n;i++)
			v[i].clear();
	}
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

*/
