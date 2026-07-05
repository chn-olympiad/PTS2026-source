#include <bits/stdc++.h>
#define fi first
#define se second
#define mk make_pair
#define pr pair<int,int>
#define lb(x) ((x)&-(x))
#define For(i,l,r) for(int i=(l);i<=(r);i++)
#define Rep(i,r,l) for(int i=(r);i>=(l);i--)
using namespace std;
const int N=1e5+3;
int T,cid,Q,n,f[2003][2003],ans[N],rk[N];
vector<int>g[N],son[N],p[N];
struct nd{
	int s,t,ops,opt,r;
}q[N];
int w(int pos,int x,int y,int r){
	if(x==y) return 1;
	if(x==pos||y==pos) return r>=2;
	return r>=3;
}
void Solve1(){
	int pos=0;
	For(i,1,n)
		if(son[i].size()==n-1) pos=i;
	cin>>Q;
	int s,t,ops,opt,r,cnt;
	while(Q--){
		cin>>s>>t>>ops>>opt>>r;
		if(s==t){cout<<"1\n";continue;}
		vector<int>S,T;
		if(ops){
			S.push_back(pos);
			if(s!=pos) S.push_back(s);
			if(t!=pos) S.push_back(t);
		}else S.push_back(s);
		if(opt){
			T.push_back(pos);
			if(s!=pos) T.push_back(s);
			if(t!=pos) T.push_back(t);
		}else T.push_back(t);
		cnt=0;
		for(int i:S)
		for(int j:T)
			cnt+=w(pos,i,j,r);		
		cout<<cnt<<"\n";
	}
}int cmp(int u,vector<int>a,vector<int>b){
	int i=a.size()-2,j=b.size()-2;
	while(i>=0&&j>=0){
		if(f[u][a[i]]>f[u][b[i]]) return 0;
		if(f[u][a[i]]<f[u][b[i]]) return 1;
		--i,--j;
	}if(i==j) return 2;
	return i<j?1:0;
}vector<int>merge(int u,vector<int>a,vector<int>b){
	vector<int>now;
	int p=0,i=0,j=0;
//	if(u==6) cout<<a.size(£©<<" "<<b.size()<<" 6666666"<<endl;
	while(i<a.size()||j<b.size()){
//			if(u==6) cout<<b[j]<<" 77777\n"; 
		if(i<a.size()&&(j==b.size()||cmp(u,g[a[i]],g[b[j]]))){
			if(!now.size()||cmp(u,g[a[i]],g[now.back()])!=2) ++p;
			f[u][a[i]]=p;
			now.push_back(a[i]);
			++i;
		}else{
			if(!now.size()||cmp(u,g[b[j]],g[now.back()])!=2) ++p;
			f[u][b[j]]=p;
			now.push_back(b[j]);
			++j;
		}
	}return now;
}void dfs(int u,int fa){
	g[u].clear();
	For(i,1,n) f[u][i]=0;
	for(int i:son[u])
		if(i!=fa) dfs(i,u);
	for(int i:son[u])
		if(i!=fa) g[u]=merge(u,g[u],g[i]);
	f[u][u]=(g[u].size()?f[u][g[u].back()]:0)+1;
	g[u].push_back(u);
	/*
	cout<<u<<":";
	for(int i:g[u]) cout<<i<<" ";
	cout<<'\n';
	for(int i:g[u]) cout<<f[u][i]<<" ";
	cout<<'\n';
	*/
}void solve2(){
	cin>>Q;
	For(i,1,Q){
		cin>>q[i].s>>q[i].t>>q[i].ops>>q[i].opt>>q[i].r;
		p[q[i].s].push_back(i);
	}
	For(i,1,n)if(p[i].size()){
		dfs(i,0);
		rk[i]=1;
		Rep(j,n-2,0)
			rk[g[i][j]]=f[i][g[i][j]]==f[i][g[i][j+1]]?rk[g[i][j+1]]:(n-j);
		for(int j:p[i]) ans[j]=rk[q[j].t]<=q[j].r;
	}For(i,1,Q) cout<<ans[i]<<"\n";
}
void MAIN_solve(){
	cin>>n;
	int x,y;
	For(i,2,n){
		cin>>x>>y;
		son[x].push_back(y);
		son[y].push_back(x);
	}if(cid==1) Solve1();
	else solve2();
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);  
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	cin>>cid;T=1;
	while(T--) MAIN_solve();
	return 0;
}
/*
0
10
8 9
4 5
2 9
10 3
7 6
4 9
4 3
1 6
10 7
1
9 6 0 0 8

*/
