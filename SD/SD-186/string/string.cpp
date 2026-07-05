#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>
#define pb push_back
#define fi first
#define se second
const int N=60,M=2026;
const int P=1e9+7,Inf=1e9;

int n,k,m;
int a[N],b[N],s[N];
int dp[M];
pii f[M];

bool check(int st)
{
	for(int i=st;i<st+n;i++)if(a[i-st+1]!=b[i])return 0;
	return 1;
}
bool dfs(int len)
{
	for(int x=0;x<(1<<len);x++){
		bool f=0;
		for(int i=1;i<=len;i++)b[i]=bool((1<<(i-1))&x);
		for(int i=1;i<=len-n+1;i++)f|=check(i);
		if(!f)continue;
		int cnt=0;
		for(int l=1;l<=len;l++)
			for(int r=l;r<=len;r++)
			{
				bool f=0;
				for(int i=l;i<=r;i++)
				{
					if(a[i-l+1]>b[i])
					{
						cnt++;
						f=1;
						break;
					}
					if(a[i-l+1]<b[i])
					{
						f=1;
						break;
					}
				}
				if(!f&&n>r-l+1)cnt++;
			}
		if(cnt==k)
		{
			for(int i=0;i<len;i++)cout<<bool((1<<i)&x);
			cout<<'\n';
			return 1;
		}
	}
	return 0;
}

void solve1()
{
	cin>>n>>k;
	m=k;
	for(int i=1;i<=n;i++)
	{
		char c;
		cin>>c;
		a[i]=c-'0';
	}
	for(int i=n;i<=15;i++){
		if(dfs(i))return;
	}
	cout<<"Impossible\n";
}
void solve2()
{
	stack<int> ans;
	memset(dp,0x3f3f,sizeof(dp));
	cin>>n>>k;
	m=k;
	for(int i=1;i<=n;i++)
	{
		char c;
		cin>>c;
		a[i]=c-'0';
	}
	for(int i=1;i<=k;i++)
	{
		if(i>n-1){
			s[i]=(n-1)*(i*2-n+2)/2;
		}
		else{
			s[i]=i*(i+1)/2;
		}
		if(s[i]>k)
		{
			m=i-1;
			break;
		}
		dp[s[i]]=i;
		f[s[i]]={0,i};
	}
	if(m<=n||n==1)
	{
		cout<<"Impossible\n";
		return;
	}
	for(int i=1;i<=m;i++)
		for(int j=s[i]+1;j<=k;j++)
		{
			if(dp[j-s[i]]+i+1<dp[j])
			{
				dp[j]=dp[j-s[i]]+i+1;
				f[j]={j-s[i],i};
			}
		 }
	int p=k;
	while(p)
	{
		ans.push(f[p].se);
		p=f[p].fi;
	}
	while(!ans.empty())
	{
		int x=ans.top();
		ans.pop();
		for(int i=1;i<=x;i++)cout<<0;
		if(!ans.empty())cout<<1;
	}
	cout<<'\n';
}
void solve3()
{
	cout<<"Impossible\n";
}

signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	int taskid,T;
	cin>>taskid>>T;
	while(T--)
	{
		if(taskid<=3)solve1();
		else if(taskid<=6)solve2();
		else solve3();
	}
	return 0;
}

