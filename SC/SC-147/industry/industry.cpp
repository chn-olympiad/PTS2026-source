#include <bits/stdc++.h>

using namespace std;

const int N=1e5+10,M=2e3+10;
long long c,n,x,y,s,t,a,b,r,st[25][N],dep[N],m,d[N],bj[M][M];
vector <int > v[N],son[N];
stack <pair <int ,int > > stk;

void dfs(int nw,int fa)
{
	dep[nw]=dep[fa]+1;
	for(int go:v[nw]) if(go!=fa)
	{
		st[0][go]=nw;
		dfs(go,nw);
	}
	return ;
}

int lca(int x,int y)
{
	if(dep[x]<dep[y]) swap(x,y);
	int hx=dep[x]-dep[y],tot=0;
	while(hx) 
	{
		if(hx&1) x=st[tot][x];
		tot++,hx>>=1; 
	}
	if(x==y) return x;
	for(int i=20;i>=0;i--) if(st[i][x]!=st[i][y]) 
	{
		x=st[i][x],y=st[i][y];
	}	
	return st[0][x];
} 

long long dis(int s,int t)
{
	return dep[s]+dep[t]-2*dep[lca(s,t)]+1;
}

void dfs2(int nw,int fa)
{
	for(int k:v[nw]) if(k!=fa)
	{
		son[nw].push_back(k);
		dfs2(k,nw);
	}
	return ;
}

bool kcmp(int x,int y) ;

int cmp(int x,int y)
{
	stk.push({x,y});
	if(bj[x][y]!=-1) return bj[x][y];
	int a=(int)son[x].size(),b=(int)son[y].size();
	if(a==0||b==0)
	{
		if(a==0&&b==0) bj[x][y]=2;
		else if(a==0) bj[x][y]=0;
		else bj[x][y]=1;
		return bj[x][y];
	}
	sort(son[x].begin(),son[x].end(),kcmp);
	sort(son[y].begin(),son[y].end(),kcmp);
	for(int i=0;i<min(a,b);i++) 
	{
		if(cmp(son[x][i],son[y][i])!=2) 
		{
			bj[x][y]=cmp(son[x][i],son[y][i]);
			break;
		}
	}
	if(bj[x][y]==-1) 
	{
		if(a==b) bj[x][y]=2;
		else if(a>b) bj[x][y]=1;
		else bj[x][y]=0;
	}
	return bj[x][y];
} 

bool kcmp(int x,int y)
{
	if(cmp(x,y)==2) return 0;
	return cmp(x,y);
}

int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%lld%lld",&c,&n);
	for(int i=1;i<n;i++) 
	{
		scanf("%lld%lld",&x,&y);
		d[x]++,d[y]++;
		v[x].push_back(y);
		v[y].push_back(x);
	}
	int rt=0;
	for(int i=1;i<=n;i++) if(d[i]==n-1) rt=i;
	dfs(1,1);
	for(int i=1;i<20;i++) 
	{
		for(int j=1;j<=n;j++) st[i][j]=st[i-1][st[i-1][j]];
	}
	scanf("%lld",&m);
	if(n<=2000) for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) bj[i][j]=-1;
	for(int i=1;i<=m;i++) 
	{
		scanf("%lld%lld%lld%lld%lld",&s,&t,&a,&b,&r);
		if(c==2)
		{
			if(a==0&&b==0) 
			{
				if(s==t) printf("1\n");
				else printf("0\n");
			}
			else if(a==1&&b==0)
			{
				printf("1\n");
			}
			else if(a==0&&b==1)
			{
				printf("1\n");
			}
			else printf("%lld\n",dis(s,t));
		}
		else if(c==1)
		{
			vector <int > f,g;
			if(a==0) f.push_back(s);
			else 
			{
				f.push_back(s);
				if(s!=t) f.push_back(t);
				if(s!=t&&s!=rt&&t!=rt) f.push_back(rt); 
			} 
			if(b==0) g.push_back(t);
			else 
			{
				g.push_back(s);
				if(s!=t) g.push_back(t);
				if(s!=t&&s!=rt&&t!=rt) g.push_back(rt); 
			}
			int res=0;
			for(int k:f) 
			{
				for(int l:g) if(dis(k,l)<=r) res++;
			} 
			printf("%d\n",res);
		}
		else if(5<=c&&c<=8)
		{
			for(int i=1;i<=n;i++) son[i].clear();
			dfs2(s,0);
			int cnt=0;
			for(int i=1;i<=n;i++) 
			{
				if(cmp(i,t)==1) cnt++;
			}
			if(1+cnt<=r) printf("1\n");
			else printf("0\n");
			while(!stk.empty()) 
			{
				pair <int ,int > sk=stk.top();
				bj[sk.first][sk.second]=bj[sk.second][sk.first]=-1;
				stk.pop();
			}
		}
	}
	return 0;
} 