#include<bits/stdc++.h>
using namespace std;
#define int long long
#define fi first
#define se second
const int N=1e6+10,mod=998244353;
int c,t; 
void solve1()
{
	int n,k;
	string s;
	cin>>n>>k>>s;
	for(int m=n;m<=15;m++) for(int tv=0;tv<(1<<m);tv++)
	{
		string t="";
		for(int i=0;i<m;i++)
		{
			if(tv&(1<<i)) t+='1';
			else t+='0';
		}
		if(t.find(s)==-1) continue;
		int f=0;
		for(int i=0;i<m;i++) for(int j=i;j<m;j++)
		{
			string q=t.substr(i,j-i+1);
			if(q<s) f++;
		}
		if(f==k)
		{
			cout<<t<<'\n';
			return;
		}
	}
	cout<<"Impossible\n";
}
int dp[2010];
void solve2()
{
	int n,k;
	string s;
	cin>>n>>k>>s;
	if(k<n*(n+1)/2-1)
	{
		cout<<"Impossible\n";
		return;
	}
	memset(dp,0x3f,sizeof(dp));
	dp[0]=0;
	for(int i=1;i<n;i++) for(int j=i*(i+1)/2;j<=k;j++) dp[j]=min(dp[j],dp[j-i*(i+1)/2]+i+1);
	int tk=k-n*(n+1)/2+1,ttk=tk;
	int mf=1e18,mi=-1;
	for(int i=0;ttk>=0;i++,ttk-=n-1) if(i+dp[ttk]<mf) mf=i+dp[ttk],mi=i;
	for(int i=1;i<=n+mi;i++) cout<<0;
	tk-=(n-1)*mi;
	while(tk) for(int i=n-1;i>=1;i--) if(tk>=i*(i+1)/2&&dp[tk]==dp[tk-i*(i+1)/2]+i+1)
	{
		tk-=i*(i+1)/2;
		cout<<1;
		for(int j=1;j<=i;j++) cout<<0;
	}
	cout<<'\n';
}
void solve3()
{
	int n,k;
	string s;
	cin>>n>>k>>s;
	int xlim=100,ylim=k+n-1,zlim=100;
	for(int sum=n;sum<=xlim+ylim+zlim;sum++) for(int x=0;x<=min(sum,xlim);x++) for(int y=n;y<=min(sum-x,ylim);y++)
	{
		int z=sum-x-y;
		if(z>zlim) continue;
		if(x*(y+z)+x*(x+1)/2+(z+n)*(z+n-1)/2+(y-n+1)*(n-1)==k)
		{
			for(int i=1;i<=x;i++) cout<<0;
			for(int i=1;i<=y;i++) cout<<1;
			for(int i=1;i<=z;i++) cout<<0;
			cout<<'\n';
			return;
		}
	}
	cout<<"Impossible\n";
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>t;
	if(c<=3) while(t--) solve1();
	else if(c<=6) while(t--) solve2();
	else if(c<=9) while(t--) solve3();
	else while(t--) cout<<"Impossible\n"; 
	return 0;
}
