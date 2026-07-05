#include<bits/stdc++.h>
//#define int long long
using namespace std;
typedef long long ll;
const ll mod=998244353;
//struct node{
//	int x,w;
//};
ll ans,inv[5005];
//vector<node>son[5005]; 
int Id,T,n,u,v,cnt,h[5005],D[5005],sz[5005],ex[5005],Sx[5005],dep[5005],psum[5005],ssum[5005],g[5005],f[5005][5005],pre[5005][5005],suf[5005][5005];
struct E{
	int v,nxt;
}e[10005];
ll add(ll x,ll y){return x+y>=mod?x+y-mod:x+y;}
ll Pow(ll x,ll y)
{
	ll a=1;
	while(y)
	{
		if(y&1ll)
			a=a*x%mod;
		x=x*x%mod,y>>=1ll;
	}
	return a;
}
void Add(int u,int v)
{
	e[++cnt]={v,h[u]};
	h[u]=cnt;
}
void dg(int x,int fa)
{
	dep[x]=dep[fa]+1,D[x]=1,sz[x]=1;
	int cnt=0;
	for(int i=h[x];i;i=e[i].nxt)
		if(e[i].v!=fa)
		{
			dg(e[i].v,x);sz[x]+=sz[e[i].v];
			D[x]=max(D[x],D[e[i].v]+1);
		}
	for(int i=h[x];i;i=e[i].nxt)
		if(e[i].v!=fa)
		{
			ex[++cnt]=e[i].v;
			psum[cnt]=0,ssum[cnt]=0;
		}
//	cout<<x<<" "<<D[x]<<" XXX\n";
	if(cnt)
	{
		pre[0][0]=1,psum[0]=0;
		for(int i=1;i<=cnt;i++)
		{
			psum[i]=psum[i-1];
			for(int j=0;j<=psum[i]+D[ex[i]];j++)
				pre[i][j]=0;
			for(int k=0;k<=D[ex[i]];k++)
				if(f[ex[i]][k])
					for(int j=0;j<=psum[i];j++)
					{
//						cout<<ex[i]<<" "<<D[ex[i]]<<" "<<psum[i]<<" "<<i<<" "<<j<<" "<<k<<" "<<pre[i-1][j]<<" "<<f[ex[i]][k]<<" InDP\n";
						pre[i][j+k]=add(pre[i][j+k],1ll*pre[i-1][j]*f[ex[i]][k]%mod);
					}
			psum[i]+=D[ex[i]];
		}
		suf[cnt+1][0]=1,ssum[cnt+1]=0;
		for(int i=cnt;i>=1;i--)
		{
			ssum[i]=ssum[i+1];
			for(int j=0;j<=ssum[i]+D[ex[i]];j++)
				suf[i][j]=0;
			for(int k=0;k<=D[ex[i]];k++)
				for(int j=0;j<=ssum[i];j++)
					if(f[ex[i]][k])
						suf[i][j+k]=add(suf[i][j+k],1ll*suf[i+1][j]*f[ex[i]][k]%mod);
			ssum[i]+=D[ex[i]];
		}
//		for(int i=0;i<=cnt+1;i++)
//			pre[i][0]=suf[i][0]=0;
//		for(int i=1;i<=cnt;i++)
//			cout<<ex[i]<<" ";
//		cout<<"Ex\n";
//		for(int i=1;i<=cnt;i++)
//		{
//			for(int j=1;j<=psum[i];j++)
//				cout<<pre[i][j]<<" ";
//			cout<<"Pre\n";
//		}
//		for(int i=1;i<=cnt;i++)
//		{
//			for(int j=1;j<=ssum[i];j++)
//				cout<<suf[i][j]<<" ";
//			cout<<"suf\n";
//		}
		for(int i=1;i<=cnt;i++)
		{
			for(int j=0;j<=psum[i-1]+ssum[i+1];j++)
				g[j]=0;
			for(int j=0;j<=psum[i-1];j++)
				if(pre[i-1][j])
					for(int k=0;k<=ssum[i+1];k++)
						g[j+k]=add(g[j+k],1ll*pre[i-1][j]*suf[i+1][k]%mod);
			for(int j=1;j<=D[ex[i]];j++)
				if(f[ex[i]][j])
					for(int k=0;k<=psum[i-1]+ssum[i+1];k++)
						if(g[k])
						{
							ll W=1ll*f[ex[i]][j]*g[k]%mod*j%mod*inv[j+k]%mod;
							f[x][j+1]=add(f[x][j+1],W);
							Sx[ex[i]]=add(Sx[ex[i]],W);
//							cout<<x<<" "<<j<<" "<<k<<" "<<ex[i]<<" "<<W<<" "<<f[ex[i]][j]<<" "<<g[k]<<" "<<j<<" "<<inv[j+k]<<" "<<ans<<"\n";
						}
		}
	}
	else
		f[x][1]=1;
//	for(int i=1;i<=D[x];i++)
//		cout<<f[x][i]<<" ";
//	cout<<"Fx\n";
//	cout<<"\n\n"; 
}
void Main()
{
	cin>>n;cnt=0;
	for(int i=1;i<=n;i++)
		h[i]=0,Sx[i]=0,sz[i]=0,D[i]=0;
	for(int i=1;i<n;i++)
	{
		cin>>u>>v;
		Add(u,v),Add(v,u);
	}
	ans=0;
	dg(1,0);
	for(int i=2;i<=n;i++)
		ans=add(ans,1ll*add(mod-Sx[i],1)*sz[i]%mod);
	for(int i=1;i<=n;i++)
		for(int j=1;j<=D[i];j++)
			f[i][j]=0;
//	for(int i=1;i<=n;i++)
//		cout<<sz[i]<<" ";
//	cout<<"\n";
	cout<<ans<<"\n";
}
void init()
{
	for(int i=1;i<=5000;i++)
		inv[i]=Pow(i,mod-2);
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	init();
	cin>>Id>>T;
	while(T--)Main();
//	while(1);
	return 0;
}
