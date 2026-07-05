#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
long long c,t,n,u,v,sum_son[5005],siz[5005],fa[5005],ans1[5005],ans2[5005],sum1,sum2;
vector<long long> e[5005];
void get_son(long long w,long long pre)
{
	siz[w]=1;
	long long len=e[w].size(),mx=0;
	if (len==0)
	{
		return;
	}
	for (int i=0;i<len;i++)
	{
		long long to=e[w][i];
		if (to==pre) continue;
		get_son(to,w);
		if (siz[to]>mx)
		{
			mx=siz[to];
		}
		sum_son[w]+=siz[to];
	}
	siz[w]+=mx;
	return;
}
void dfs(long long w,long long pre)
{
	long long len=e[w].size();
	if (len==0) return;
	for (int i=0;i<len;i++)
	{
		long long to=e[w][i];
		if (to==pre) continue;
		if (w==1)
		{
			long long fz=sum_son[w]-siz[to];
			long long fm=sum_son[w];
			long long tmp=__gcd(fz,fm);
			fz/=tmp;
			fm/=tmp;
			ans1[to]=fz;
			ans2[to]=fm;
		}
		else
		{
			long long fm=ans2[w]*sum_son[w]/__gcd(ans2[w],sum_son[w]);
			long long fz=fm/ans2[w]*ans1[w]+fm/sum_son[w]*(sum_son[w]-siz[to]);
			long long tmp=__gcd(fz,fm);
			fz/=tmp;
			fm/=tmp;
			ans1[to]=fz;
			ans2[to]=fm;
		}
		dfs(to,w);		
	}
	return;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	while(t--)
	{
		memset(siz,0,sizeof(siz));
		memset(fa,0,sizeof(fa));
		memset(sum_son,0,sizeof(sum_son));
		memset(ans1,0,sizeof(ans1));
		memset(ans2,0,sizeof(ans2));
		sum1=sum2=0;
		for (int i=1;i<=n;i++)
		{
			e[i].clear();
		}
		cin>>n;
		for (int i=1;i<n;i++)
		{
			cin>>u>>v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		get_son(1,0);
		ans1[1]=ans2[1]=0;
		dfs(1,0);
		for (int i=2;i<=n;i++)
		{
			if (i==2)
			{
				sum1=ans1[i];
				sum2=ans2[i];
				long long tmp=__gcd(sum1,sum2);
				sum1/=tmp;
				sum2/=tmp;
				continue;
			}
			long long fm=sum2*ans2[i]/__gcd(sum2,ans2[i]);
			long long fz=fm/sum2*sum1+fm/ans2[i]*ans1[i];
			long long tmp=__gcd(fm,fz);
			fm/=tmp;
			fz/=tmp;
			sum1=fz;
			sum2=fm;
		}
		cout<<sum1/sum2<<"\n";
	}
	return 0;
}
