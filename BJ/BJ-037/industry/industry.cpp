#include <bits/stdc++.h>
using namespace std;

const int N=1e5+5;

vector<int> g[N];

int f(int x,int y,int rt)
{
	if(x==y)
		return 1;

	if(rt==x)
		return 2;

	if(rt==y)
		return 2;

	return 3;
}

vector<int> get_path(int s,int t,int rt)
{
	if(s==t)
		return {s};

	vector<int> ans;
	ans.push_back(s);
	ans.push_back(t);
	if(s!=rt && t!=rt)
		ans.push_back(rt);
	return ans;
}

int fa[N][20], dep[N];

void dfs(int x)
{
	for(int i=1;i<20;i++)
		fa[x][i]=fa[fa[x][i-1]][i-1];

	for(auto to:g[x])
		if(to!=fa[x][0])
		{
			fa[to][0]=x;
			dep[to]=dep[x]+1;
			dfs(to);
		}
}

int lca(int x,int y)
{
	if(dep[x]<dep[y])
		swap(x,y);

	for(int i=19;i>=0;i--)
		if(dep[fa[x][i]]>=dep[y])
			x=fa[x][i];

	if(x==y)
		return x;

	for(int i=19;i>=0;i--)
		if(fa[x][i]!=fa[y][i])
			x=fa[x][i], y=fa[y][i];

	return fa[x][0];
}

int getpoint(int x,int y)
{
	return dep[x]+dep[y]-dep[lca(x,y)]*2+1;
}

vector<int> seq, vec[N];

int check(int x,int y)
{
	sort(vec[x].begin(),vec[x].end(),greater<int>());
	sort(vec[y].begin(),vec[y].end(),greater<int>());
	for(int i=0;i<min(vec[x].size(),vec[y].size());i++)
	{
		if(vec[x][i]>vec[y][i])
			return 1;

		if(vec[x][i]<vec[y][i])
			return -1;
	}

	if(vec[x].size()>vec[y].size())
		return 1;

	if(vec[x].size()<vec[y].size())
		return -1;

	return 0;
}

bool cmp(int x,int y)
{
	return check(x,y)>=0;
}

int pos[N], par[N], res[15][15];

void dfs2(int x)
{
	for(auto to:g[x])
		if(to!=par[x])
		{
			par[to]=x;
			dfs2(to);
		}
	seq.push_back(x);
}

int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c,n;
	cin >> c >> n;
	for(int i=1;i<n;i++)
	{
		int x,y;
		scanf("%d %d",&x,&y);
		g[x].push_back(y);
		g[y].push_back(x);
	}

	dep[1]=1, dfs(1);

	if(c==1)
	{
		int rt=0;
		for(int i=1;i<=n;i++)
			if(g[i].size()==n-1)
				rt=i;

		int m;
		cin >> m;
		for(int i=1;i<=m;i++)
		{
			int s,t,ox,oy,r;
			scanf("%d %d %d %d %d",&s,&t,&ox,&oy,&r);
			vector<int> vs={s}, vt={t};
			vector<int> Pathx=(ox==0?vs:get_path(s,t,rt));
			vector<int> Pathy=(oy==0?vt:get_path(s,t,rt));
			int ans=0;
			for(auto x:Pathx)
				for(auto y:Pathy)
					ans += f(x,y,rt)<=r;
			printf("%d\n",ans);
		}
		return 0;
	}

	if(c==2)
	{
		int m;
		cin >> m;
		for(int i=1;i<=m;i++)
		{
			int s,t,ox,oy,r;
			scanf("%d %d %d %d %d",&s,&t,&ox,&oy,&r);
			if(ox && oy)
				printf("%d\n",getpoint(s,t));
			else if(ox || oy)
				printf("1\n");
			else if(s==t)
				printf("1\n");
			else
				printf("0\n");
		}
		return 0;
	}

	if(c==5 || c==6)
	{
		for(int x=1;x<=n;x++)
		{
			seq.clear();
			par[x]=-1;
			dfs2(x);
			vector<int> ranking;
			for(auto y:seq)
			{
				for(int i=0;i<ranking.size();i++)
				{
					if(i && check(ranking[i],ranking[i-1])==0)
						pos[ranking[i]]=pos[ranking[i-1]];
					else
						pos[ranking[i]]=ranking.size()-i;
				}

				ranking.push_back(y);
				for(auto p:ranking)
				{
					vec[p].clear();
					for(auto w:g[p])
						if(w!=par[p])
							vec[p].push_back(pos[w]);
				}

				sort(ranking.begin(),ranking.end(),cmp);
			}

			for(int i=0;i<ranking.size();i++)
			{
				if(i && check(ranking[i],ranking[i-1])==0)
					res[x][ranking[i]]=res[x][ranking[i-1]];
				else
					res[x][ranking[i]]=i+1;
			}
		}

		int m;
		cin >> m;
		for(int i=1;i<=m;i++)
		{
			int s,t,ox,oy,r;
			scanf("%d %d %d %d %d",&s,&t,&ox,&oy,&r);
			if(res[s][t]<=r)
				printf("1\n");
			else
				printf("0\n");
		}
	}
	return 0;
}