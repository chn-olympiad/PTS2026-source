#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
//Win@2026SX_Day1#AK!
int c,t,n,ni[5005];
vector<int> a[5005],to[5005];
vector<pair<int,int> > dp[5005];
vector<vector<int> > q,h;
int f[5005],ff[5005],bj[5005];
int ksm(int x,int y)
{
	if(y==1) return x;
	int mid=ksm(x,y>>1);
	if(y&1) return 1ll*mid*mid%mod*x%mod;
	return 1ll*mid*mid%mod;
}
void dfs(int x,int fa)
{
	if(x==1) a[x].push_back(0);
	for(int i=0;i<a[x].size();i++)
		if(a[x][i]==fa)
		{
			for(int j=i;j<a[x].size()-1;j++) a[x][j]=a[x][j+1];
			break;
		}
	for(int i=0;i<a[x].size()-1;i++)
		dfs(a[x][i],x),to[x].push_back(0);
	int s=0;
	vector<int> yu;
	for(int i=0;i<=a[x].size();i++) q.push_back(yu);
	for(int i=0;i<=a[x].size();i++) h.push_back(yu);
	q[0].push_back(1);
	for(int i=0;i<a[x].size()-1;i++)
	{
		int max1=0;
		for(int j=0;j<dp[a[x][i]].size();j++) max1=max(max1,dp[a[x][i]][j].first);
		for(int j=0;j<=s+max1;j++) q[i+1].push_back(0); 
		for(int j=0;j<dp[a[x][i]].size();j++)
			for(int k=0;k<=s;k++)
				q[i+1][k+dp[a[x][i]][j].first]=(q[i+1][k+dp[a[x][i]][j].first]+1ll*q[i][k]*dp[a[x][i]][j].second)%mod;		
		s+=max1;
	}
	h[a[x].size()].push_back(1),s=0;
	for(int i=a[x].size()-2;i>=0;i--)
	{
		int max1=0;
		for(int j=0;j<dp[a[x][i]].size();j++) max1=max(max1,dp[a[x][i]][j].first);
		for(int j=0;j<=s+max1;j++) h[i+1].push_back(0);
		for(int j=0;j<dp[a[x][i]].size();j++)
			for(int k=0;k<=s;k++)
				h[i+1][k+dp[a[x][i]][j].first]=(h[i+1][k+dp[a[x][i]][j].first]+1ll*h[i+2][k]*dp[a[x][i]][j].second)%mod;
		s+=max1;
	}
	for(int i=0;i<a[x].size()-1;i++)
	{
		for(int j=0;j<=q[i].size()+h[i+2].size()-2;j++) f[j]=0;
		for(int j=0;j<q[i].size();j++)
			for(int k=0;k<h[i+2].size();k++)
				f[j+k]=(f[j+k]+q[i][j]*1ll*h[i+2][k]%mod)%mod; 
		for(int j=0;j<dp[a[x][i]].size();j++)
		{
		//	memset(ff,0,sizeof(ff));
			for(int k=min(n-dp[a[x][i]][j].first,(int)q[i].size()+(int)h[i+2].size()-2);k>=0;k--)
				ff[k+dp[a[x][i]][j].first]=f[k]*1ll*dp[a[x][i]][j].second%mod;
			long long sum=0;
			for(int k=dp[a[x][i]][j].first;k<=min(min(n-dp[a[x][i]][j].first,(int)q[i].size()+(int)h[i+2].size()-2)+dp[a[x][i]][j].first,n);k++)
				sum=(sum+dp[a[x][i]][j].first*1ll*ni[k]%mod*ff[k]%mod)%mod;
			if(!sum) continue ;
			if(!bj[dp[a[x][i]][j].first+1]) dp[x].push_back({dp[a[x][i]][j].first+1,0});
			bj[dp[a[x][i]][j].first+1]=(bj[dp[a[x][i]][j].first+1]+sum)%mod;
			to[x][i]=(to[x][i]+sum)%mod;
		}
		dp[a[x][i]].clear();
	}
	q.clear(),h.clear();
	if(a[x].size()==1) bj[1]=1,dp[x].push_back({1,1});
	for(int i=0;i<dp[x].size();i++)
		dp[x][i].second=bj[dp[x][i].first],bj[dp[x][i].first]=0;
}
long long ans=0;
void dfss(int x,int now)
{
	ans=(ans+now)%mod;
	for(int i=0;i<a[x].size()-1;i++) dfss(a[x][i],(now+((1-to[x][i]*1ll)%mod+mod)%mod)%mod);
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	for(int i=0;i<=5000;i++) ni[i]=ksm(i,mod-2);
	cin>>c>>t;
	while(t--)
	{
		cin>>n;
		for(int i=1;i<n;i++)
		{
			int u,v;
			cin>>u>>v;
			a[u].push_back(v),a[v].push_back(u);
		}
		dfs(1,0);
		ans=0;
		dfss(1,0);
		cout<<ans<<"\n";
		for(int i=1;i<=n;i++) a[i].clear(),dp[i].clear(),to[i].clear();
	}
	return 0;
}
//11:00 
