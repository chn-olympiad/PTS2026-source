#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int tc, n, q, f[20][N], de[N], rk[N], mp[N], si[N], RT, mn=1e9;
vector <int> g[N], v[N], p[N];
map <pair<int,int>, int> S;
void dfs(int x, int fa){
	de[x]=de[fa]+1;
	f[0][x]=fa;
	for(int i=1; i<19; i++)f[i][x]=f[i-1][f[i-1][x]];
	for(auto y:g[x])if(y!=fa){
		dfs(y,x);
	}
}
int lca(int x, int y){
	if(de[x]<de[y])swap(x,y);
	for(int i=18; i>=0; i--)if(de[x]-(1<<i)>=de[y])x=f[i][x];
	if(x==y)return x;
	for(int i=18; i>=0; i--)if(f[i][x]!=f[i][y])x=f[i][x], y=f[i][y];
	return f[0][x];
}
int dist(int x, int y){
	return de[x]+de[y]-2*de[lca(x,y)]+1;
}
void dfs2(int x, int fa){
	// cout<<fa<<' '<<x<<'\n';
	f[0][x]=fa;
	for(auto y:g[x])if(y!=fa){
		dfs2(y,x);
		de[x]=max(de[x],de[y]+1);
	}
}
bool cmp(int x, int y){
	int t=min(p[x].size(),p[y].size());
	for(int i=0; i<t; i++)if(p[x][i]!=p[y][i])return p[x][i]<p[y][i];
	return p[x].size()<p[y].size();
}
bool eq(int x, int y){
	return !cmp(x,y)&&!cmp(y,x);
}
void solve(int x){
	// memset(rk,-1,sizeof rk);
	for(int i=0; i<=n+2; i++)de[i]=mp[i]=0, rk[i]=-1;
	// memset(de,0,sizeof de);
	// memset(mp,0,sizeof mp);
	dfs2(x,0);
	for(int i=0; i<=n+1; i++)v[i].clear(),p[i].clear();
	for(int i=1; i<=n; i++)v[de[i]].push_back(i);
	int nrk=0, tot=0;
	for(int i=0; i<=n; i++){
		for(auto y:v[i])sort(p[y].begin(),p[y].end(),greater<int>());
		sort(v[i].begin(),v[i].end(),cmp);
		for(int j=0; j<v[i].size(); j++){
			if(!j||!eq(v[i][j],v[i][j-1]))nrk=++tot;
			else ++tot;
			rk[v[i][j]]=nrk;mp[nrk]++;
			if(f[0][v[i][j]])p[f[0][v[i][j]]].push_back(nrk);
		}
	}
	// cout<<rk[7]<<' '<<rk[17]<<'\n';
	// for(int i=1; i<=n; i++)cout<<rk[i]<<' ';
	// cout<<'\n';
	for(int i=1; i<=n; i++)rk[i]=n-rk[i]+2-mp[rk[i]];
	// for(int i=1; i<=n; i++)cout<<rk[i]<<' ';
	// cout<<'\n';
}
int pd[N];
void dfs3(int x, int fa){
	si[x]=1;
	int mx=0;
	for(auto y:g[x])if(y!=fa){
		dfs3(y,x);
		si[x]+=si[y];mx=max(mx,si[y]);
		de[x]=max(de[x],de[y]+1);
	}
	mx=max(mx,n-si[x]);
	if(mx<mn)RT=x;
}
void dfs4(int x, int fa){
	pair<int,int> mx={-1,-1}, sx=mx;
	for(auto y:g[x])if(y!=fa){
		pair<int,int> p={de[y]+1,si[y]};
		if(p>mx)sx=mx,mx=p;
		else if(p>sx)sx=p;
	}
	int flg=0;
	for(auto y:g[x])if(y!=fa){
		pair<int,int> p={de[y]+1,si[y]};
		if(p==mx){
			pd[y]=max(pd[x]+1,sx.first+2);
		}
		else pd[y]=max(pd[x]+1,mx.first+2);
	}
	pair<int,int> p={pd[x],n-si[x]};
	if(p>mx)sx=mx,mx=p;
	else if(p>sx)sx=p;
	if(mx==(pair<int,int>){pd[x],n-si[x]})S[{x,fa}]=1;
	for(auto y:g[x])if(y!=fa){
		pair<int,int> p={de[y]+1,si[y]};
		if(p==mx){
			S[{x,y}]=1;
			flg++;
		}
	}
	for(auto y:g[x])if(y!=fa){
		dfs4(y,x);
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>tc>>n;
	for(int i=1; i<n; i++){
		int u, v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	cin>>q;
	if(tc==1){
		int rt=0;
		for(int i=1; i<=n; i++)if(g[i].size()==n-1)rt=i;
		while(q--){
			int x, y, t1, t2, r;
			cin>>x>>y>>t1>>t2>>r;
			vector <int> X;
			vector <int> Y;
			// cout<<x<<' '<<y<<' '<<t1<<' '<<t2<<' '<<r<<'\n';;
			if(x==y||!t1)X.push_back(x);
			else{
				X.push_back(rt);
				if(x!=rt)X.push_back(x);
				if(y!=rt)X.push_back(y);
			}
			if(x==y||!t2)Y.push_back(y);
			else{
				Y.push_back(rt);
				if(x!=rt)Y.push_back(x);
				if(y!=rt)Y.push_back(y);
			}
			int ans=0;
			// for(auto x:X)cout<<x<<' ';
			// cout<<'\n';
			// for(auto y:Y)cout<<y<<' ';
			// cout<<'\n';
			for(auto x:X)for(auto y:Y){
				// cout<<x<<' '<<y<<' '<<rt<<'\n';
				if(x==rt){
					if(y==rt)ans++;
					else ans+=(r>=2);
				}
				else{
					if(x==y)ans++;
					else if(y==rt)ans+=(r>=2);
					else ans+=(r>=3);
				}
			}
			cout<<ans<<'\n';
			// return 0;
		}
	}
	if(tc==2){
		dfs(1,0);
		while(q--){
			int x, y, t1, t2, r;
			cin>>x>>y>>t1>>t2>>r;
			if(t1&&t2)cout<<dist(x,y)<<'\n';
			else if(t1||t2)cout<<"1\n";
			else cout<<(x==y)<<'\n';
		}
	}
	if(5<=tc&&tc<=8){
		while(q--){
			int x, y, t1, t2, r;
			cin>>x>>y>>t1>>t2>>r;
			solve(x);
			// cout<<rk[y]<<' '<<r<<'\n';
			cout<<(rk[y]<=r)<<'\n';
		}
	}
	if(tc==3||tc==4){
		dfs3(1,0);
		dfs4(1,0);
		solve(RT);
		for(int i=1; i<=n; i++)if(rk[i]==2)S[{RT,i}]=2;
		int tot=0;
		while(q--){
			int x, y, t1, t2, r;
			cin>>x>>y>>t1>>t2>>r;tot++;
			if(x==y)cout<<"1\n";
			else{
				if(S.count({x,y})){
					if(x!=RT||S[{x,y}]==2)cout<<"1\n";
					else cout<<"0\n";
				}
				else cout<<"0\n";
			}
		}
	}
	return 0;
}