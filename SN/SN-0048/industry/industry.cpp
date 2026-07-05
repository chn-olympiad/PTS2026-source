#include<bits/stdc++.h>
#define ull unsigned long long
using namespace std;

const int maxn=100005;
int _,n,m,dep[maxn],fa[20][maxn];
vector<int> g[maxn];
void dfs(int u,int fth){
	fa[0][u]=fth;
	dep[u]=dep[fth]+1;
	for(int i=1;i<=19;i++) fa[i][u]=fa[i-1][fa[i-1][u]];
	for(int v:g[u]) if(v!=fth) dfs(v,u);
}
int lca(int u,int v){
	if(dep[u]<dep[v]) swap(u,v);
	for(int i=19;i>=0;i--) if(dep[fa[i][u]]>=dep[v]) u=fa[i][u];
	if(u==v) return u;
	for(int i=19;i>=0;i--) if(fa[i][u]!=fa[i][v]) u=fa[i][u],v=fa[i][v];
	return fa[0][u];
}
vector<int> get(int x,int y){
	int u=lca(x,y);
	vector<int> res;
	while(x!=u){
		res.push_back(x);
		x=fa[0][x];
	}
	while(y!=u){
		res.push_back(y);
		y=fa[0][y];
	}
	res.push_back(u);
	return res;
}
namespace s1{
	int rt;
	int f(int x,int y){
		if(x==rt){
			if(y==x) return 1;
			return 2;
		}
		else{
			if(y==x) return 1;
			if(y==rt) return 2;
			return 3;
		}
	}
	signed main(){
		for(int i=1;i<=n;i++){
			if((int)g[i].size()==n-1){
				rt=i;
				break;
			}
		}
		dfs(1,0);
		cin>>m;
		while(m--){
			vector<int> px,py;
			int s,t,ox,oy,r,ans=0;
			cin>>s>>t>>ox>>oy>>r;
			if(ox) px=get(s,t);
			else px.push_back(s);
			if(oy) py=get(s,t);
			else py.push_back(t);
			for(int x:px){
				for(int y:py){
					ans+=(f(x,y)<=r);
				}
			}
			cout<<ans<<'\n';
		}
		return 0;
	}
}
namespace s2{
	signed main(){
		cin>>m;
		dfs(1,0);
		while(m--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(ox&&oy) cout<<dep[s]+dep[t]-2*dep[lca(s,t)]+1<<'\n';
			else if(ox||oy||s==t) cout<<"1\n";
			else cout<<"0\n";
		}
		return 0;
	}
}
const ull RD=mt19937_64(time(0))();
ull sft(ull x){
	x^=RD;
	x^=x<<13;
	x^=x>>7;
	x^=x<<17;
	x^=RD;
	return x;
}
ull hsh[maxn];
vector<int> vec[maxn],e[maxn];
int s[maxn],t[maxn],ox[maxn],oy[maxn],r[maxn],ans[maxn];
int ff(int x){
	return e[x].empty();
}
void dfs1(int u,int fth){
	hsh[u]=0;
	for(int v:g[u]){
		if(v==fth) continue;
		e[u].push_back(v);
		dfs1(v,u);
		hsh[u]+=sft(hsh[v]);
	}
}
bool cmpp(int x,int y){
	if(ff(x)&&ff(y)) return 0;
	if(ff(x)) return 1;
	if(ff(y)) return 0;
	for(int i=0;i<(int)min(e[x].size(),e[y].size());i++){
		if(hsh[e[x][i]]!=hsh[e[y][i]]){
			return cmpp(e[x][i],e[y][i]);
		}
	}
	return e[x].size()<e[y].size();
}
bool cmp(int x,int y){
	return cmpp(y,x);
}
namespace s3{
	void dfs2(int u){
		for(int v:e[u]) dfs2(v);
		sort(e[u].begin(),e[u].end(),cmp);
	}
	int p[maxn],rk[maxn];
	signed main(){
		cin>>m;
		for(int i=1;i<=m;i++){
			cin>>s[i]>>t[i]>>ox[i]>>oy[i]>>r[i];
			vec[s[i]].push_back(i);
		}
		for(int i=1;i<=n;i++){
			for(int j=1;j<=n;j++) e[j].clear();
			dfs1(i,0);
			dfs2(i);
			for(int j=1;j<=n;j++) p[j]=j;
			sort(p+1,p+n+1,cmp);
			int tot=0;
			for(int j=1;j<=n;j++){
				++tot;
				if(j==1||hsh[p[j]]!=hsh[p[j-1]]){
					rk[p[j]]=tot;
				}
				else{
					rk[p[j]]=rk[p[j-1]];
				}
			}
			for(int x:vec[i]){
				ans[x]=(rk[t[x]]<=r[x]);
			}
		}
		for(int i=1;i<=m;i++) cout<<ans[i]<<'\n';
		return 0;
	}
}
namespace s4{
	void del(vector<int> &v,int x){
		for(int i=0;i<(int)v.size();i++){
			if(v[i]==x){
				v.erase(v.begin()+i);
				return;
			}
		}
	}
	void dfs2(int u,int fth){
		sort(e[u].begin(),e[u].end(),cmp);
		for(int x:vec[u]){
			if(t[x]==u) ans[x]=1;
			else if(hsh[t[x]]==hsh[e[u][0]]) ans[x]=1;
			else ans[x]=0;
		}
		for(int v:g[u]){
			if(v==fth) continue;
			hsh[u]-=sft(hsh[v]);
			hsh[v]+=sft(hsh[u]);
			del(e[u],v);
			e[v].push_back(u);
			dfs2(v,u);
			hsh[v]-=sft(hsh[u]);
			hsh[u]+=sft(hsh[v]);
			del(e[v],u);
			e[u].push_back(v);
		}
	}
	signed main(){
		dfs1(1,0);
		cin>>m;
		for(int i=1;i<=m;i++){
			cin>>s[i]>>t[i]>>ox[i]>>oy[i]>>r[i];
			vec[s[i]].push_back(i);
		}
		dfs2(1,0);
		for(int i=1;i<=m;i++) cout<<ans[i]<<'\n';
		return 0;
	}
}
signed main(){
//	return system("fc out.out 10.ans"),0;
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>_>>n;
	for(int i=1,x,y;i<n;i++){
		cin>>x>>y;
		g[x].push_back(y);
		g[y].push_back(x);
	}
	if(_==1) return s1::main();
	if(_==2) return s2::main();
	if(_==3||_==4) return s4::main();
	return s3::main();
//	if(_==3||_==4) return s3::main();
//	return s4::main();
}
