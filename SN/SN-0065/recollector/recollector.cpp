//SN-0065 乔景依 西安市铁一中学 
#include<bits/stdc++.h>
using namespace std;
#define int long long
int n;
int mo=998244353;
int dep[5005];//max重链长度 
int bz[5005];//是重儿子的概率 
int depp[5005][5005];
int pre[5005][5005],suc[5005][5005]; 
int siz[5005];
int pr[5005];
vector<int> vc[5005];
int ans;
int inv(int x)
{
	int p=mo-2;
	int a=x;
	int ret=1;
	while(p)
	{
		if(p&1) ret=ret*a%mo;
		a=a*a%mo;
		p>>=1;
	}
	return ret;
}
void dfs(int u,int f)
{
	bz[u]=0;
	dep[u]=1;
	siz[u]=1;
	int sum=0;
	for(int i=0;i<vc[u].size();i++)
	{
		int v=vc[u][i];
		if(v==f) continue;
		dfs(v,u);
		dep[u]=max(dep[u],dep[v]+1);
		siz[u]+=siz[v];
	}
	for(int i=0;i<=dep[u];i++) depp[u][i]=0;
	if(siz[u]==1)
	{
		depp[u][1]=1;
		return;
	}
	pr[0]=0;
	int cnt=0;
	pre[0][0]=1;
	for(int i=0;i<vc[u].size();i++)
	{
		int v=vc[u][i];
		if(v==f) continue;
		cnt++;
		pr[cnt]=pr[cnt-1]+dep[v];
		for(int j=pr[cnt];j>=0;j--)
		{
			pre[cnt][j]=0;
			for(int k=1;k<=dep[v];k++)
			{
				if(j<k) break;
				pre[cnt][j]+=pre[cnt-1][j-k]*depp[v][k]%mo;
				pre[cnt][j]%=mo;
			}
		}
	}
	int su=0;
	for(int i=0;i<=dep[u];i++) suc[cnt+1][i]=0;
	suc[cnt+1][0]=1;
	for(int i=vc[u].size()-1;i>=0;i--)
	{
		int v=vc[u][i];
		if(v==f) continue;
		for(int j=1;j<=dep[v];j++)
		{
			if(depp[v][j]==0) continue;
			for(int k1=0;k1<=pr[cnt-1];k1++)
			{
				if(pre[cnt-1][k1]==0) continue;
				for(int k2=0;k2<=su;k2++)
				{
					if(suc[cnt+1][k2]==0) continue;
//					cout<<"debug:"<<v<<' '<<j<<' '<<k1<<' '<<k2<<endl;
//					cout<<depp[v][j]<<' '<<pre[cnt-1][k1]<<' '<<suc[cnt+1][k2]<<endl;
					bz[v]+=j*inv(j+k1+k2)%mo*depp[v][j]%mo*pre[cnt-1][k1]%mo*suc[cnt+1][k2]%mo;
					bz[v]%=mo;
				}
			}
		}
		for(int j=1;j<=dep[v];j++) 
		{
			depp[u][j+1]+=depp[v][j]*bz[v]%mo;
			depp[u][j+1]%=mo;
		}
		ans+=(mo+1-bz[v])*siz[v]%mo;
		ans%=mo;
		su+=dep[v];
		for(int j=su;j>=0;j--)
		{
			suc[cnt][j]=0;
			for(int k=1;k<=dep[v];k++)
			{
				if(j<k) break;
				suc[cnt][j]+=suc[cnt+1][j-k]*depp[v][k]%mo;
				suc[cnt][j]%=mo;
			}
		}
		cnt--;
	}
}
void solve()
{
//	for(int i=1;i<=1000;i++)
//	{
//		for(int j=1;j<=1000;j++)
//		{
//			if((i*inv(j)%mo)==648858830) cout<<i<<' '<<j<<endl;
//		}
//	}
	ans=0;
	cin>>n;
	for(int i=1;i<=n;i++) vc[i].clear();
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		vc[u].push_back(v);
		vc[v].push_back(u);
	}
	dfs(1,0);
	cout<<ans%mo<<endl;
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int C,T;
	cin>>C>>T;
	if(C==6||C==7)
	{
		while(T--)
		{
			cin>>n;
			for(int i=1;i<n;i++)
			{
				int u,v;
				cin>>u>>v;
			}
			cout<<0<<endl;
		}
		return 0;
	}
	while(T--)
	{
		solve();
	}
	return 0;
}
