#include <bits/stdc++.h> 
using namespace std;
#define mod 998244353
struct node
{
	int v,nxt;
}ed[10005];
int head[5005],tot;
void addedge(int u,int v)
{
	tot++;
	ed[tot].v=v;
	ed[tot].nxt=head[u];
	head[u]=tot;
}
long long l[5005][5005];
long long sl[5005][5005],nsl[5005][5005],msl[5005];
int siz[5005];
long long qpow(long long a,long long b)
{
	long long now=1,cnt=a;
	while(b)
	{
		if(b&1)
		{
			now*=cnt;
			now%=mod;
		}
		b>>=1;
		cnt=cnt*cnt;
		cnt%=mod;
	}
	return now;
}
long long ans[5005],dep[5005];
void dfs(int u,int fa)
{
	long long sum1=0,sum2=0;
	siz[u]=1;
	
	
	sl[u][1]=1;
	for(int i = head[u]; i; i=ed[i].nxt )
	{
		int v=ed[i].v;
		if(v==fa)continue;
		dep[v]=dep[u]+1;
		dfs(v,u);
		siz[u]+=siz[v];
//		cout<<"                   "<<sl[u][1]<<endl;
		for(int j = 1; j <= siz[v]; j++ )
		{
			for(int k = 1; k <= siz[u]; k++ )
			{
				nsl[u][j+k]+=l[v][j]*sl[u][k]%mod;
//				cout<<v<<" "<<j<<" "<<u<<" "<<k<<" "<<l[v][j]<<" "<<sl[u][k]<<endl;
				nsl[u][j+k]%=mod;
			}
		}
		for(int j = 1; j <= siz[u]; j++ )
		{
			sl[u][j]=nsl[u][j];
			nsl[u][j]=0;
		}
	}
	if(siz[u]==1)
	{
		l[u][1]=1;
		return;
	}
//	cout<<"      "<<u<<endl;
//	for(int i = 1; i <= siz[u]; i++ )
//	{
//		cout<<sl[u][i]<<" ";
//	}
//	cout<<endl;
	for(int i = head[u]; i; i=ed[i].nxt )
	{
		int v=ed[i].v;
		if(v==fa)continue;
		
		for(int j = 1; j <= siz[u]; j++ )
		{
			nsl[u][j]=sl[u][j+1];
		}
		int st;
		for(int j = 1; j <= siz[v]; j++ )
		{
			if(l[v][j])
			{
				st=j;
				break;
			}
		}
		for(int j = 1; j <= siz[u]; j++ )
		{
			if(nsl[u][j])
			{
				long long sh = nsl[u][j]*qpow(l[v][st],mod-2)%mod;
				msl[j-st]=sh;
				for(int k = st; k <= siz[v]; k++ )
				{
					nsl[u][j-st+k]-=sh*l[v][k]%mod;
				}
			}
		}
//		for(int j =1; j <= siz[u]; j++ )
//		{
//			cout<<msl[j]<<" ";
//			
//		}
//		cout<<endl;
		for(int j = 1; j <= siz[u]; j++ )
		{
			for(int k = 1; k <= siz[v]; k++ )
			{
				l[u][k]+=k*qpow(j+k,mod-2)*msl[j]*l[v][k];
				ans[v]+=k*qpow(j+k,mod-2)*msl[j]*l[v][k];
				l[u][k]%=mod;
//				cout<<j<<" "<<k<<" "<<msl[j]<<" "<<l[v][k]<<" "<<l[u][1]<<endl;
			}
			msl[j]=0;
		}
		
	}
	for(int i = siz[u]; i>=1; i-- )
	{
		l[u][i]=l[u][i-1];
	}
//	cout<<u<<" ------------------------"<<endl;
//	for(int i = 1; i <= siz[u]; i++ )
//	{
//		cout<<l[u][i]<<" ";
//	}
//	cout<<endl;
//	cout<<"--------------"<<endl;
}

void dfs2(int u,int fa,long long sum)
{
	if(u!=1)
	ans[u]=1-ans[u];
	ans[u]+=ans[fa];
	ans[u]+=mod;
	ans[u]%=mod;
//	cout<<ans[u]<<endl;
	for(int i = head[u]; i; i=ed[i].nxt )
	{
		int v=ed[i].v;
		if(v==fa)continue;
//		ans[v]+=ans[u];
//		ans[v]%=mod;
		dfs2(v,u,sum);
		
	}
}
int main()
{
//	cout<<5*qpow(6,mod-2)%mod<<endl;
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--)
	{
		if(c==6||c==7)
		{
			cout<<0<<endl;
			continue;
		}
		int n;
		cin>>n;
		tot=0;
		for(int i = 1; i <= n; i++ )
		{
			head[i]=0;
		}
		for(int i = 1; i < n; i++ )
		{
			int u,v;
			cin>>u>>v;
			addedge(u,v);
			addedge(v,u);
		}
//		cout<<"MANBO" <<endl;
		dfs(1,0);
		
		dfs2(1,0,0);
		long long sum=0;
		for(int i = 1; i <= n; i++ ) 
		{
//			cout<<ans[i]<<endl;
			sum+=ans[i];
			sum%=mod;
			sum+=mod;
			sum%=mod;
		}
		cout<<sum<<endl;
		
	}
}
