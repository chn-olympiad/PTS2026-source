#include<bits/stdc++.h>
#define int long long
#define N 100005
#define M 20
using namespace std;
int c,n,m,dep[N],f[N][M];
vector<int> e[N];
void solveA()
{
	int root=0;
	for(int i=1;i<=n;i++)
	    if(e[i].size()==n-1)
	        root=i;
	cin>>m;
	while(m--)
	{
		int s,t,ox,oy,r,ans=0;
		cin>>s>>t>>ox>>oy>>r;
		if(s==t) ox=oy=0;
		vector<int> xs,ys;
		if(ox==0) xs.push_back(s);
		else
		{
			xs.push_back(s);
			xs.push_back(t);
			if(s!=root&&t!=root)
			    xs.push_back(root);
		}
		if(oy==0) ys.push_back(t);
		else
		{
			ys.push_back(s);
			ys.push_back(t);
			if(s!=root&&t!=root)
			    ys.push_back(root);
		}
		for(auto x:xs)
		{
			if(x==root)
			{
				for(auto y:ys)
				{
					if(y==root) ans++;
					else if(y!=root&&r>1) ans++;
				}
			}
			else
			{
				for(auto y:ys)
				{
					if(y==x) ans++;
					else if(y==root&&r>1) ans++;
					else if(r>2) ans++;
				}
			}
		}
		cout<<ans<<endl;
	}
}
void dfs(int fa,int now)
{
	dep[now]=dep[fa]+1;
	f[now][0]=fa;
	for(int i=1;i<M;i++)
	    f[now][i]=f[f[now][i-1]][i-1];
	for(auto to:e[now])
	    if(to!=fa) dfs(now,to);
}
int lca(int x,int y)
{
	if(dep[y]>dep[x]) swap(x,y);
	for(int i=M-1;i>=0;i--)
	{
		if(dep[f[x][i]]>=dep[y])
		    x=f[x][i];
	}
	if(x==y) return x;
	for(int i=M-1;i>=0;i--)
	{
		if(f[x][i]!=f[y][i])
		{
			x=f[x][i];
			y=f[y][i];
		}
	}
	return f[x][0];
}
void solveB()
{
	dep[1]=1;
	for(auto to:e[1])
	    dfs(1,to);
	cin>>m;
	while(m--)
	{
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(ox==0&&oy==0)
		{
			if(s==t) cout<<1<<endl;
			else cout<<0<<endl;
		}
		else if(ox==0||oy==0)
			cout<<1<<endl;
		else
		{
			int ans=dep[s]+dep[t]-2*dep[lca(s,t)]+1;
			cout<<ans<<endl;
		}
	}
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i=1,u,v;i<n;i++)
    {
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	if(c==1)
		solveA();
	else
	    solveB();
    return 0;
}
