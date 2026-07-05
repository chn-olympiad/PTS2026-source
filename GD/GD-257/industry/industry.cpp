#include<bits/stdc++.h>
using namespace std;
int C,n;
vector<int> g[114514];

int f[100005][19],dpt[114514];
void dfs(int p,int fa)
{
	f[p][0]=fa;
	dpt[p]=dpt[fa]+1;
	for(const int &v:g[p])if(v!=fa)dfs(v,p);
}

int lca(int x,int y)
{
	if(dpt[x]<dpt[y])swap(x,y);
	for(int i=18;i>=0;--i)if(dpt[x]-dpt[y]>>i)x=f[x][i];
	if(x==y)return x;
	for(int i=18;i>=0;--i)if(f[x][i]!=f[y][i])x=f[x][i],y=f[y][i];
	return f[x][0];
}

inline const pair<unsigned long long,unsigned long long> fff(unsigned long long x,unsigned long long y)
{
	x+=y;
	x^=x<<7;
	x^=616;
	x^=y>>5;
	x^=x<<12;
	x^=919;
	y^=y>>7;
	y^=919;
	y^=x<<5;
	y^=y>>1;
	y^=616;
	y-=x;
	return {x,y};
}
int fa[114514];
pair<unsigned long long,unsigned long long> hsh[114514];
int aaa[114514];
inline bool cmp(int a,int b)
{
	if(hsh[a].first==0&&hsh[a].second==0)return false;
	if(hsh[b].first==0&&hsh[b].second==0)return true;
	if(hsh[a]==hsh[b])return false;
	for(int i=0;i<g[a].size()-1&&i<g[b].size()-1;i++)if(hsh[g[a][i]]!=hsh[g[b][i]])
	{
		return cmp(g[a][i],g[b][i]);
	}
	return g[a].size()<g[b].size();
}
void dfs1(int p,int faa)
{
	unsigned long long x=114,y=415;
	fa[p]=faa;
	for(const int &v:g[p])if(v!=faa)dfs(v,p),x+=hsh[v].first^hsh[v].second,y^=hsh[v].first+hsh[v].second;
	hsh[p]=fff(x,y);
	sort(g[p].begin(),g[p].end(),cmp);
}

inline void slv2()
{
	int m;scanf("%d",&m);
	while(m--)
	{
		int s,t,r;
		scanf("%d %d %*d %*d %d",&s,&t,&r);
		g[s].push_back(0);
		dfs1(s,0);
		for(int i=1;i<=n;i++)aaa[i]=i;
		nth_element(aaa+1,aaa+r,aaa+n+1);
		bool fl=0;
		for(int i=1;i<=r;i++)if(aaa[i]==t)fl=true;
		printf("%d\n",fl);
		g[s].pop_back();
	}
}

int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d %d",&C,&n);
	for(int i=1,u,v;i<n;i++)scanf("%d %d",&u,&v),g[u].push_back(v),g[v].push_back(u);
	if(C>=5&&C<=8)
	{
		slv2();
		return 0;
	}
	int ct=0; 
	for(int i=1;i<=n;i++)if(g[i].size()==n-1)ct=i;
	dfs(1,0);
	for(int i=1;i<19;i++)
	{
		for(int j=1;j<=n;j++)
		{
			f[j][i]=f[f[j][i-1]][i-1];
		}
	}
	int m;scanf("%d",&m);
	while(m--)
	{
		int s,t,o1,o2,r;
		scanf("%d %d %d %d %d",&s,&t,&o1,&o2,&r);
		if(r==1)
		{
			if(o1&&o2)printf("%d\n",dpt[s]+dpt[t]-dpt[lca(s,t)]*2+1);
			else if(o1||o2||s==t)printf("1\n");
			else printf("0\n");
		}
		else if(C==1)
		{
			if(r>=3)
			{
				printf("%d\n",(o1?dpt[s]+dpt[t]-dpt[lca(s,t)]*2+1:1)*(o2?dpt[s]+dpt[t]-dpt[lca(s,t)]*2+1:1));
			}
			else printf("%d\n",(o1?dpt[s]+dpt[t]-dpt[lca(s,t)]*2+1:1)*(o2?dpt[s]+dpt[t]-dpt[lca(s,t)]*2+1:1)
								-(s!=ct&&t!=ct&&s!=t?1:0)*(o1&&o2?2:1));
		}
		//else?
	}
	return 0;
}
