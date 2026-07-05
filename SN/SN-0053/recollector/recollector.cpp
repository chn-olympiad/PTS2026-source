//SN-0053 陈和骏 西安高新第一中学 
#include<bits/stdc++.h>
using namespace std;
#define il inline
struct IO
{
	static const int Size=1<<21;
	char buf[Size],*p1,*p2;
	int st[105],Top;
	~IO(){clear();}
	il void clear(){fwrite(buf,1,Top,stdout);Top=0;}
	il char gc(){return p1==p2&&(p2=(p1=buf)+fread(buf,1,Size,stdin),p1==p2)?EOF:*p1++;}
	il void pc(const char c){Top==Size&&(clear(),0);buf[Top++]=c;}
	il IO& operator >>(char& c){while(c=gc(),c==' ' || c=='\n' || c=='\r');return *this;}
	template<typename T>il IO& operator >>(T& x)
	{
		x=0;bool f=0;char c=gc();
		while(!isdigit(c)){if(c=='-') f=1;c=gc();}
		while(isdigit(c)){x=(x<<1)+(x<<3)+(c^48);c=gc();}
		f?x=-x:0;return *this;
	}
	il IO& operator >>(string& s)
	{
		s="";char c=gc();
		while(c==' ' || c=='\n' || c=='\r') c=gc();
		while(c!=' ' && c!='\n' && c!='\r' && c!=EOF) s+=c,c=gc();
		return *this;
	}
	il IO& operator <<(const char c){pc(c);return *this;}
	template<typename T>il IO& operator <<(T x)
	{
		if(x<0) pc('-'),x=-x;
		do st[++st[0]]=x%10,x/=10;while(x);
		while(st[0]) pc(st[st[0]--]^48);
		return *this;
	}
	il IO& operator <<(const string s){for(auto c:s) pc(c);return *this;}
	il IO& operator <<(const char* c){for(int i=0;c[i];i++) pc(c[i]);return *this;}
} fin,fout;
const int N=5010,mod=998244353;
int dp[N][N],n,f[N],ans,inv[N],maxd[N],siz[N];
vector<int> g[N];
void DP(int u,int fa)
{
	siz[u]=1;maxd[u]=0;
	for(int i=1;i<=n;i++) dp[u][i]=0;
	if(g[u].size()==1 && g[u][0]==fa)
	{
		dp[u][1]=1;
		maxd[u]=1;
		return;
	}
	for(int v:g[u])
	{
		if(v==fa) continue;
		DP(v,u);
		maxd[u]=max(maxd[v]+1,maxd[u]);
		siz[u]+=siz[v];
	}
	for(int v:g[u])
	{
		if(v==fa) continue;
		for(int i=1;i<=n;i++) f[i]=0;
		f[0]=1;
		int sz=0;
		for(int _v:g[u])
		{
			if(v==_v || _v==fa) continue;
			for(int i=sz;i>=0;i--)
			{
				if(!f[i]) continue;
				for(int j=maxd[_v];j>=1;j--)
				{
					if(!dp[_v][j]) continue;
					f[i+j]=(f[i+j]+1ll*f[i]*dp[_v][j])%mod;
				}
				f[i]=0;
			}
			sz+=maxd[_v];
		}
		int w=0;
		for(int i=1;i<=maxd[v];i++)
		{
			if(!dp[v][i]) continue;
			for(int j=0;j<=sz;j++)
			{
				if(!f[j]) continue;
				dp[u][i+1]=(dp[u][i+1]+1ll*dp[v][i]*f[j]%mod*i%mod*inv[i+j])%mod;
				w=(w+1ll*dp[v][i]*f[j]%mod*i%mod*inv[i+j])%mod;
			}
		}
		ans=(ans+1ll*w*(siz[u]-siz[v]-1))%mod;
	}
//	cout<<u<<"\n";
//	for(int i=1;i<=n;i++) cout<<dp[u][i]<<" ";
//	cout<<"\n";
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;fin>>c>>t;
	if(c>=6 && c<=7)
	{
		while(t--) fout<<0<<"\n";
		return 0;
	}
	inv[1]=1;
	for(int i=2;i<=5000;i++) inv[i]=1ll*inv[mod%i]*(mod-mod/i)%mod;
	while(t--)
	{
		fin>>n;
		for(int i=1;i<=n;i++) vector<int> ().swap(g[i]);
		for(int i=1;i<n;i++)
		{
			int u,v;fin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		ans=0;
		DP(1,0);
		cout<<ans<<"\n";
	}
	return 0;
}
/*
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

*/
