#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define rep(i,a,b) for(int i=a;i<=b;i++)
const int mod=998244353;
int ksm(int x,int y)
{
	int ans=1;
	while(y)
	{
		if(y&1) ans=1ll*ans*x%mod;
		x=1ll*x*x%mod;
		y>>=1;
	}
	return ans;
}
int inv[200010];
int c,t,n;
vector<int> g[200010];
int dp[5010][5010];
int siz[5010];
int tp[5010],tmp[5010],as[5010],tpp[5010];
int ff[5010];
int son[5010];
void dfs(int x,int f)
{
	siz[x]=1;
	int nsiz=0;
	for(auto i:g[x])
	{
		if(i==f) continue;
		dfs(i,x);
		siz[x]+=siz[i];
		if(siz[i]>siz[son[x]]) son[x]=i;
	}
	//cout<<x<<" "<<son[x]<<endl;
	if(siz[x]==1)
	{
		dp[x][1]=1;
		return;
	}
	memset(tp,0,sizeof(tp));
	nsiz=siz[son[x]];
	rep(j,0,nsiz) tp[j]=dp[son[x]][j];
	memset(tmp,0,sizeof(tmp));
	memset(as,0,sizeof(as));
	memset(tpp,0,sizeof(tpp));
	for(auto i:g[x])
	{
		if(i==f||i==son[x]) continue;
		for(int j=nsiz;j>=0;j--)
		{
			for(int k=0;k<=siz[i];k++)
			{
				tmp[j+k]+=1ll*dp[i][k]*tp[j]%mod;
				tmp[j+k]%=mod;
			}
		}
		nsiz+=siz[i];
		for(int j=nsiz;j>=0;j--)
		{
			tp[j]=tmp[j];tmp[j]=0;
		}
	}
	rep(j,0,nsiz) tpp[j]=tp[j];
	for(auto i:g[x])
	{
		if(i==f) continue;
		if(i==son[x]) continue;
		//tpchuyi dp[i]
		rep(j,0,nsiz) tp[j]=tpp[j];
		int qaq=0;
		while(dp[i][qaq]==0) ++qaq;
		for(int j=0;j<=nsiz-siz[i];j++)
		{
			if(tp[j+qaq]==0) 
			{
				tmp[j]=0;continue;
			}
			int q=1ll*tp[j+qaq]*ksm(dp[i][qaq],mod-2)%mod;
			tmp[j]=q;
			//if(x==1) cout<<j<<" "<<q<<endl;
			for(int k=0;k<=siz[i];k++)
			{
				tp[j+k+qaq]-=1ll*q*dp[i][k+qaq]%mod;
				tp[j+k+qaq]%=mod;
			}
		}
		for(int k=0;k<=siz[i];k++)
		{
			//xuan changduweik
			int aa=0;
			for(int j=0;j<=nsiz-siz[i];j++)
			{
				aa+=1ll*inv[j+k]*tmp[j]%mod;aa%=mod;
			}
			aa=1ll*aa*k%mod;aa=1ll*aa*dp[i][k]%mod;
			ff[i]+=aa;
			as[k]+=aa;
			as[k]%=mod;ff[i]%=mod;
		}
	}
	
	
	
	memset(tp,0,sizeof(tp));
	nsiz=0;
	tp[0]=1;
	memset(tmp,0,sizeof(tmp));
	memset(tpp,0,sizeof(tpp));
	for(auto i:g[x])
	{
		if(i==f||i==son[x]) continue;
		for(int j=nsiz;j>=0;j--)
		{
			for(int k=0;k<=siz[i];k++)
			{
				tmp[j+k]+=1ll*dp[i][k]*tp[j]%mod;
				tmp[j+k]%=mod;
			}
		}
		nsiz+=siz[i];
		for(int j=nsiz;j>=0;j--)
		{
			tp[j]=tmp[j];tmp[j]=0;
		}
	}  
	nsiz+=siz[son[x]];
		int i=son[x];
		//tpchuyi dp[i]
		for(int k=0;k<=siz[i];k++)
		{
			//xuan changduweik
			int aa=0;
			for(int j=0;j<=nsiz-siz[i];j++)
			{
				aa+=1ll*inv[j+k]*tp[j]%mod;aa%=mod;
			}
			aa=1ll*aa*k%mod;aa=1ll*aa*dp[i][k]%mod;
			ff[i]+=aa;
			as[k]+=aa;
			as[k]%=mod;ff[i]%=mod;
		}
	rep(j,1,siz[x]) dp[x][j]=as[j-1];
}
signed main()
{
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	rep(i,1,10000) inv[i]=ksm(i,mod-2);
	while(t--)
	{
		cin>>n;
		memset(dp,0,sizeof(dp));
		memset(son,0,sizeof(son));
		memset(siz,0,sizeof(siz));
		memset(ff,0,sizeof(ff));
		rep(i,1,n) g[i].clear();
		rep(i,1,n-1) 
		{
			int u,v;
			cin>>u>>v;
			g[u].push_back(v);g[v].push_back(u);
		}
		dfs(1,1);
		int ans=0;
		rep(i,2,n)
		{
			//cout<<ff[i]<<" "<<i<<endl;
			ans+=1ll*siz[i]*(1-ff[i])%mod;ans=(ans%mod+mod)%mod;
		}
		cout<<ans<<'\n';
	}
}
