#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
#define fi first
#define se second
#define pub push_back
#define mkp make_pair
#define all(x) x.begin(),x.end()
#define Cl(x) memset(x,0,sizeof(x))
const int N=0;

int deg[505],cid;
void init(int c,int t){cid=c;}
void report(int c);
void invert(vector<int>s);

int d[505][505],n;
void du(vector<int>s,bool qwq=0){
	if(qwq)invert(s);
	for(auto x:s)for(auto y:s)if(x<y){
		if(d[x][y])--deg[x],--deg[y];else ++deg[x],++deg[y];
		d[x][y]=d[y][x]^=1;
	}
}
void ers(int x){
	for(int i=1;i<=n;i++)if(d[x][i]){
		d[x][i]=d[i][x]=0;
		--deg[x],--deg[i];
	}
}
int k,go[505][505],vis[505][505];
void dfs(int x,int y){
	for(int p=0;p<=k;p++)if(x>=p&&y>=k-p&&!vis[x-p+(k-p)][y-(k-p)+p]){
		vis[x-p+(k-p)][y-(k-p)+p]=1;
		go[x-p+(k-p)][y-(k-p)+p]=k-p;
		// cerr<<x<<","<<y<<" -> "<<x-p+(k-p)<<","<<y-(k-p)+p<<"\n";
		dfs(x-p+(k-p),y-(k-p)+p);
	}
}

void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
	::k=--k;::n=n;
	for(int i=1;i<=n;i++)deg[i]=0;
	for(int i=0;i<m;i++)++deg[u[i]],++deg[v[i]],d[u[i]][v[i]]=d[v[i]][u[i]]=1;
	// cerr<<n<<","<<k<<": ";
	// for(int i=1;i<=n;i++)cerr<<deg[i]<<",\n"[i==n];
	int ans=0;
	if(cid>=5&&cid<=7){
		for(int i=1;i<=n;i++)if((deg[i]&1)==(n-1&1))ans+=n-1;else ans+=n-2;
		ans/=2;
		report(ans);
		return;
	}
	for(int x=0;x<=n;x++)for(int y=0;x+y<=n;y++)vis[x][y]=0,go[x][y]=-1;
	for(int x=n;~x;x--)for(int y=0;x+y<=n;y++)if(!vis[x][y]){
		vis[x][y]=1;
		dfs(x,y);
	}
	for(int i=1,ps=n-1;i<=n;i++,ps--){
		// cerr<<i<<": "<<deg[i];
		while(~go[deg[i]][ps-deg[i]]){
			int p=go[deg[i]][ps-deg[i]];
			vector<int>s;
			s.push_back(i);
			for(int j=i+1,c=0;j<=n&&c<p;j++)if(d[i][j])s.push_back(j),++c;
			for(int j=i+1,c=0;j<=n&&c<k-p;j++)if(!d[i][j])s.push_back(j),++c;
			du(s);
			// cerr<<" -> "<<deg[i];
		}
		// cerr<<"\n";
		ans+=deg[i];
		ers(i);
	}
	// cerr<<ans<<" qwq\n";
	report(ans);
}