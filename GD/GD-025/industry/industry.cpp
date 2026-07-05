#include<cstdio>
#include<vector>
#include<algorithm>
using namespace std;
long long i,j,k,n,m,u[110000],v[110000],num[110000],*mp[110000],x[110000],y[110000],w1[110000],w2[110000],r[110000],rk[2100][2100],fa[110000],sd[110000],ll,ww[110000],deep[110000],ff[20][110000];
vector<long long> val[110000];
void dfs(long long x)
{
	long long i;
	sd[x]=0;
	for(i=1;i<=mp[x][0];i++)
	if(mp[x][i]!=fa[x])
	{
		fa[mp[x][i]]=x;
		dfs(mp[x][i]);
		if(sd[mp[x][i]]+1>sd[x])
		sd[x]=sd[mp[x][i]]+1;
	}
}
void dfs2(long long x)
{
	long long i;
	deep[x]=deep[fa[x]]+1;
	ff[0][x]=fa[x];
	for(i=1;i<=16;i++)
	ff[i][x]=ff[i-1][ff[i-1][x]];
	for(i=1;i<=mp[x][0];i++)
	if(mp[x][i]!=fa[x])
	{
		fa[mp[x][i]]=x;
		dfs2(mp[x][i]);
	}
}
long long lca(long long a,long long b)
{
	long long i;
	if(deep[a]<deep[b])
	{
		i=a;
		a=b;
		b=i;
	}
	for(i=16;i>=0;i--)
	if(deep[ff[i][a]]>=deep[b])
	a=ff[i][a];
	if(a==b)
	return a;
	for(i=16;i>=0;i--)
	if(ff[i][a]!=ff[i][b])
	{
		a=ff[i][a];
		b=ff[i][b];
	}
	return fa[a];
}
long long solve(long long x,long long y,long long v)
{
	if(x==y)
	return 1;
	if(x==ll||y==ll)
	return v>=2;
	return v>=3;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%*d%lld",&n);
	for(i=1;i<n;i++)
	{
		scanf("%lld%lld",&u[i],&v[i]);
		num[u[i]]++;
		num[v[i]]++;
	}
	for(i=1;i<=n;i++)
	{
		mp[i]=new long long[num[i]+1];
		mp[i][0]=0;
	}
	for(i=1;i<n;i++)
	{
		mp[u[i]][0]++;
		mp[u[i]][mp[u[i]][0]]=v[i];
		mp[v[i]][0]++;
		mp[v[i]][mp[v[i]][0]]=u[i];
	}
	scanf("%lld",&m);
	for(i=1;i<=m;i++)
	scanf("%lld%lld%lld%lld%lld",&x[i],&y[i],&w1[i],&w2[i],&r[i]);
	for(i=1;i<=m;i++)
	if(r[i]>1)
	break;
	if(i>m)
	{
		dfs2(1);
		for(i=1;i<=m;i++)
		if(w1[i]+w2[i]==0)
		if(x[i]==y[i])
		printf("1\n");
		else
		printf("0\n");
		else if(w1[i]+w2[i]==1)
		printf("1\n");
		else
		printf("%lld\n",deep[x[i]]+deep[y[i]]-2*deep[lca(x[i],y[i])]+1);
		return 0;
	}
	for(i=1;i<=n;i++)
	if(mp[i][0]==n-1)
	break;
	if(i<=n)
	{
		ll=i;
		for(i=1;i<=m;i++)
		{
			if(w1[i]==0&&w2[i]==0)
			k=solve(x[i],y[i],r[i]);
			else if(w1[i]==1&&w2[i]==0)
			{
				k=solve(x[i],y[i],r[i]);
				if(x[i]!=y[i])
				{
					k=k+solve(y[i],y[i],r[i]);
					if(x[i]!=ll&&y[i]!=ll)
					k=k+solve(ll,y[i],r[i]);
				}
			}
			else if(w1[i]==0&&w2[i]==1)
			{
				k=solve(x[i],y[i],r[i]);
				if(x[i]!=y[i])
				{
					k=k+solve(x[i],x[i],r[i]);
					if(x[i]!=ll&&y[i]!=ll)
					k=k+solve(x[i],ll,r[i]);
				}
			}
			else
			{
				k=solve(x[i],y[i],r[i]);
				if(x[i]!=y[i])
				{
					k=k+solve(x[i],x[i],r[i])+solve(y[i],x[i],r[i])+solve(y[i],y[i],r[i]);
					if(x[i]!=ll&&y[i]!=ll)
					k=k+solve(ll,x[i],r[i])+solve(ll,ll,r[i])+solve(ll,y[i],r[i])+solve(x[i],ll,r[i])+solve(y[i],ll,r[i]);
				}
			}
			printf("%lld\n",k);
		}
		return 0;
	}
	for(i=1;i<=n;i++)
	{
		fa[i]=0;
		dfs(i);
		for(j=1;j<=n;j++)
		num[j]=j;
		sort(num+1,num+n+1,[](long long x,long long y)->bool{return sd[x]<sd[y];});
		ll=1;
		for(j=1;j<=n;j++)
		{
			val[num[j]].clear();
			for(k=1;k<=mp[num[j]][0];k++)
			if(mp[num[j]][k]!=fa[num[j]])
			val[num[j]].push_back(n-rk[i][mp[num[j]][k]]);
			sort(val[num[j]].begin(),val[num[j]].end(),[](long long x,long long y)->bool{return x>y;});
			if(j==n||sd[num[j]]!=sd[num[j+1]])
			{
				for(k=0;k<=j-ll;k++)
				ww[k]=k+ll;
				sort(ww,ww+j-ll+1,[](long long x,long long y)->bool{return val[num[x]]<val[num[y]];});
				rk[i][num[ww[j-ll]]]=n-j+1;
				for(k=j-ll-1;k>=0;k--)
				if(val[num[ww[k]]]!=val[num[ww[k+1]]])
				rk[i][num[ww[k]]]=n-k-ll+1;
				else
				rk[i][num[ww[k]]]=rk[i][num[ww[k+1]]];
				ll=j+1;
			}
		}
	}
	for(i=1;i<=m;i++)
	if(rk[x[i]][y[i]]<=r[i])
	printf("1\n");
	else
	printf("0\n");
}
// goodbye OI
 
