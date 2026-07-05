#include<cstdio>
#include<vector>
using namespace std;
constexpr int N=5000,M=998244353;
struct edge
{
	int to,val;
};
vector<edge>e[N+5];
vector<int>f[N+5];
int inv[N+5];
inline int qpow(int x,int y)
{
	int re=1;
	while(y)
	{
		if(y&1)
			re=(long long)re*x%M;
		y>>=1;
		x=(long long)x*x%M;
	}
	return re;
}
inline int iinv(int x)
{
	return qpow(x,M-2);
}
int solve1(int p,int fa)
{
	int h=1;
	vector<int>sum(1,1);
	for(edge t:e[p])
	{
		if(t.to==fa)
			continue;
		h=max(h,solve1(t.to,p)+1);
		int edp=sum.size()-1,edt=f[t.to].size()-1;
		vector<int>tmp(edp+edt+1);
		for(int i=0;i<=edp;i++)
		{
			for(int j=0;j<=edt;j++)
				tmp[i+j]=(tmp[i+j]+(long long)sum[i]*f[t.to][j])%M;
		}
		sum=tmp;
	}
	f[p].resize(h+1,0);
	for(edge &t:e[p])
	{
		if(t.to==fa)
			continue;
		int edp=sum.size()-1,edt=f[t.to].size()-1,invt=iinv(f[t.to][edt]);
		vector<int>tmp(edp-edt+1),ts=sum;
		for(int i=edp;i>=edt;i--)
		{
			tmp[i-edt]=(long long)ts[i]*invt%M;
			for(int j=edt;j>=0;j--)
				ts[i-j]=((ts[i-j]-(long long)tmp[i-edt]*f[t.to][edt-j])%M+M)%M;
		}
		for(int i=0;i<=edp-edt;i++)
		{
			for(int j=1;j<=edt;j++)
			{
				int x=(long long)tmp[i]*f[t.to][j]%M*j%M*inv[i+j]%M;
//				printf("%d %d\n",j,x);
				f[p][j+1]=(f[p][j+1]+x)%M;
				t.val=(t.val+x)%M;
			}
		}
		t.val=(1-t.val+M)%M;
	}
	if(h==1)
		f[p][1]=1;
//	printf("%d:\n",p);
//	int tsum=0;
//	for(int i=1;i<=h;i++)
//	{
//		printf("%d ",f[p][i]);
//		tsum=(tsum+f[p][i])%M;
//	}
//	printf("@%d\n",tsum);
	return h;
}
void solve2(int p,int fa,int sum,int &ans)
{
	ans=(ans+sum)%M;
	for(edge t:e[p])
	{
		if(t.to==fa)
			continue;
		solve2(t.to,p,(sum+t.val)%M,ans);
	}
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	inv[1]=1;
	for(int i=2;i<=N;i++)
		inv[i]=(long long)(M-M/i)*inv[M%i]%M;
	int c,T;
	scanf("%d%d",&c,&T);
	while(T--)
	{
		int n;
		scanf("%d",&n);
		for(int i=1;i<n;i++)
		{
			int u,v;
			scanf("%d%d",&u,&v);
			e[u].push_back({v,0});
			e[v].push_back({u,0});
		}
		solve1(1,0);
		int ans=0;
		solve2(1,0,0,ans);
		printf("%d\n",ans);
		for(int i=1;i<=n;i++)
		{
			e[i].clear();
			f[i].clear();
		}
	}
	return 0;
}
