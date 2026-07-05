#include<bits/stdc++.h>
using namespace std;
#define il inline
#define int long long
struct IO
{
	static const int Size=1<<21;
	char buf[Size],*p1,*p2;
	int st[105],Top;
	~IO(){clear();}
	il void clear(){fwrite(buf,1,Top,stdout);Top=0;}
	il char gc(){return p1==p2&&(p2=(p1=buf)+fread(buf,1,Size,stdin),p1==p2)?EOF:*p1++;}
	il void pc(const char c){Top==Size&&(clear(),0);buf[Top++]=c;}
	il IO& operator >>(char& c){while(c=gc(),c==' ' || c=='\n' || c=='\r');return *this;}
	template<typename T>il IO& operator >>(T& x)
	{
		x=0;bool f=0;char c=gc();
		while(!isdigit(c)){if(c=='-') f=1;c=gc();}
		while(isdigit(c)){x=(x<<1)+(x<<3)+(c^48);c=gc();}
		f?x=-x:0;return *this;
	}
	il IO& operator >>(string& s)
	{
		s="";char c=gc();
		while(c==' ' || c=='\n' || c=='\r') c=gc();
		while(c!=' ' && c!='\n' && c!='\r' && c!=EOF) s+=c,c=gc();
		return *this;
	}
	il IO& operator <<(const char c){pc(c);return *this;}
	template<typename T>il IO& operator <<(T x)
	{
		if(x<0) pc('-'),x=-x;
		do st[++st[0]]=x%10,x/=10;while(x);
		while(st[0]) pc(st[st[0]--]^48);
		return *this;
	}
	il IO& operator <<(const string s){for(auto c:s) pc(c);return *this;}
	il IO& operator <<(const char* c){for(int i=0;c[i];i++) pc(c[i]);return *this;}
} fin,fout;
const int N=100010;
vector<int> g[N];
int d[N],son[N],siz[N],f[N],top[N],du[N],val[N],vis[N];
queue<int> q;
vector<int> id,b[N];
void get_son(int u,int fa)
{
	siz[u]=1;d[u]=d[fa]+1;f[u]=fa;
	for(int v:g[u])
	{
		if(v==fa) continue;
		get_son(v,u);
		if(siz[v]>siz[son[u]]) son[u]=v;
	}
}
void get_top(int u,int t)
{
	top[u]=t;
	if(son[u]) get_top(son[u],t);
	for(int v:g[u])
	{
		if(v==f[u] || v==son[u]) continue;
		get_top(v,v);
	}
}
int query_dis(int u,int v)
{
	int ret=0;
	while(top[u]!=top[v])
	{
		if(d[top[u]]<d[top[v]]) swap(u,v);
		ret+=d[u]-d[top[u]]+1;
		u=f[top[u]];
	}
	if(d[u]<d[v]) swap(u,v);
	ret+=d[u]-d[v]+1;
	return ret;
}
void get_fa(int u,int fa)
{
	f[u]=fa;du[fa]++;
	for(int v:g[u])
	{
		if(v==fa) continue;
		get_fa(v,u);
	}
}
bool cmp(int x,int y)
{
	int len=min(b[x].size(),b[y].size());
	for(int i=0;i<len;i++)
	{
		if(b[x][i]>b[y][i]) return true;
		else if(b[y][i]>b[x][i]) return false;
	}
	return b[x].size()>b[y].size();
}
signed main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;fin>>c;
	if(c==2)
	{
		int n,m;fin>>n;
		for(int i=1;i<n;i++)
		{
			int u,v;fin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		get_son(1,0);get_top(1,1);
		fin>>m;
		for(int i=1;i<=m;i++)
		{
			int u,v,ox,oy,r;fin>>u>>v>>ox>>oy>>r;
			if(ox==0 && oy==0 && u!=v) fout<<0<<"\n";
			else if(ox==0 || oy==0) fout<<1<<"\n";
			else fout<<query_dis(u,v)<<"\n";
		}
		return 0;
	}
	int n,m;fin>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;fin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	fin>>m;
	while(m--)
	{
		int x,y,ox,oy,r;fin>>x>>y>>ox>>oy>>r;
		get_fa(x,0);
		int tot=1;
		for(int i=1;i<=n;i++) vis[i]=0,vector<int> ().swap(b[i]);
		for(int i=1;i<=n;i++) if(du[i]==0) q.push(i),val[i]=1;
		while(!q.empty() || id.size())
		{
			if(q.empty())
			{
				for(int i:id) sort(b[i].begin(),b[i].end()),reverse(b[i].begin(),b[i].end());
				sort(id.begin(),id.end(),cmp);
				for(int i=0;i<(int)id.size();i++)
				{
					if(i==0) val[id[i]]=++tot;
					else
					{
						if(b[id[i]]==b[id[i-1]]) val[id[i]]=tot;
						else val[id[i]]=++tot;
					}
					q.push(id[i]);
				}
				id.clear();
			}
			else
			{
				int u=q.front();q.pop();
				int v=f[u];du[v]--;
				if(v==0) continue;
				b[v].push_back(val[u]);
				if(!du[v]) id.push_back(v);
			}
		}
		int cnt=1;
		for(int i=1;i<=n;i++) if(val[i]>val[y]) cnt++;
		if(cnt<=r) cout<<1<<"\n";
		else cout<<0<<"\n";
	}
	return 0;
}
/*
0
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2

*/
