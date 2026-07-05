#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
const int N=1e5+5;
int c,test;
int n,m;
vector<int>G[N];
int dep[N],fa[N][20];
void dp(int u,int ff){
	dep[u]=dep[ff]+1;
	fa[u][0]=ff;
	for(int i=0;i<G[u].size();i++){
		int v=G[u][i];
		if(v==ff) continue;
		dp(v,u);
	}
	for(int j=1;j<20;j++) fa[u][j]=fa[fa[u][j-1]][j-1];
}
int lca(int x,int y){
	if(dep[x]>dep[y]) swap(x,y);
	int delta=dep[y]-dep[x];
	for(int j=0;j<20;j++) if((1<<j)&delta) y=fa[y][j];
	if(x==y) return x;
	for(int j=19;j>=0;j--){
		if(fa[x][j]!=fa[y][j]) x=fa[x][j],y=fa[y][j];
	}
	return fa[x][0];
}
void solve2(){
	dp(1,0);
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(ox==0||oy==0) cout<<"1\n";
		else{
			int x=lca(s,t);
			cout<<dep[s]-dep[x]+dep[t]-dep[x]+1<<'\n';
		}
	}
}
int pa[N],nson[N],len[N];
int cp[3005][3005];
bool vs[3005][3005];
//jiyihua
int cmp(int x,int y){
	if(vs[x][y]) return cp[x][y];
	vs[x][y]=1;
	if(len[x]!=len[y]){
		if(len[x]<len[y]) return cp[x][y]=1;
		return cp[x][y]=-1;
	}
	for(int i=0;i<min(nson[x],nson[y]);i++){
		int v1=G[x][i],v2=G[y][i];
		int key=cmp(v1,v2);
		if(key!=0) return key;
	}
	if(nson[x]<nson[y]) return cp[x][y]=1;
	if(nson[x]==nson[y]) return cp[x][y]=0;
	return cp[x][y]=-1;
}
void dfs(int u,int ff){
	pa[u]=ff;
	int pos=-1;
	nson[u]=0,len[u]=0;
	for(int i=0;i<G[u].size();i++){
		int v=G[u][i];
		if(v==ff){
			pos=i;
			continue;
		}
		dfs(v,u);
		len[u]=max(len[u],len[v]);
		++nson[u];
	}
	len[u]++;
	if(nson[u]==0) return;
	if(pos>=0) swap(G[u][pos],G[u][G[u].size()-1]);
	return;
}
bool cmp2(int x,int y){
	if(len[x]!=len[y]) return len[x]>len[y];
	return cmp(x,y)<0?1:0;
}
void dfs2(int u){
	for(int i=0;i<nson[u];i++){
		dfs2(G[u][i]);
	}
	sort(G[u].begin(),G[u].end(),cmp2);
}
int per[N],f[3005][3005];
void solve3(){
	for(int x=1;x<=n;x++){
		for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) vs[i][j]=0;
		for(int i=1;i<=n;i++) per[i]=i;
		dfs(x,0);
		dfs2(x);
		sort(per+1,per+n+1,cmp2);
		int now=0;
		f[x][per[1]]=1;
		for(int i=2;i<=n;i++){
			if(cmp(per[i],per[i-1])!=0) now=i;
			f[x][per[i]]=now;
		}
	}
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(f[s][t]<=r) cout<<"1\n";
		else cout<<"0\n";
	}
}
int root;
int check(int x,int y,int r){
	if(x==y) return 1;
	if(x==root){
		if(y==root) return 1;
		if(2<=r) return 1;
		return 0;
	}
	else{
		if(y==root){
			if(2<=r) return 1;
			return 0;
		}
		else{
			if(x==y) return 1;
			if(3<=r) return 1;
			return 0;
		}
	}
}
int a[N];
void solve1(){
	if(G[1].size()==n) root=1;
	else root=G[1][0];
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		int nd=0;
		if(s==root){
			if(t==root) a[++nd]=s;
			else a[++nd]=s,a[++nd]=t;
		}
		else{
			if(t==root){
				a[++nd]=s,a[++nd]=t;
			}
			else if(t==s) a[++nd]=s;
			else a[++nd]=s,a[++nd]=root,a[++nd]=t;
		}
		if(ox==0&&oy==0){
			cout<<check(s,t,r)<<'\n';
		}
		else if(ox==0&&oy==1){
			int res=0;
			for(int i=1;i<=nd;i++) res+=check(s,a[i],r);
			cout<<res<<'\n';
		}
		else if(ox==1&&oy==0){
			int res=0;
			for(int i=1;i<=nd;i++){
				res+=check(a[i],t,r);
			}
			cout<<res<<'\n';
		}
		else{
			int res=0;
			for(int i=1;i<=nd;i++){
				for(int j=1;j<=nd;j++){
					res+=check(a[i],a[j],r);
				}
			}
			cout<<res<<'\n';
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	cin>>c;
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	cin>>m;
	if(c==1) solve1();
	else if(c==2) solve2();
	else if(c==5||c==6) solve3();	
	else{
		solve3();
	}
	return 0;
}




