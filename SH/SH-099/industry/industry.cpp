#include<bits/stdc++.h>
using namespace std;
const int N=100009;
int n,m;
vector<int> to[N];
int p[N][30],d[N];
void dfs(int u,int fa){
	p[u][0]=fa; d[u]=d[fa]+1;
	for(int i=0;i<to[u].size();i++){
		int v=to[u][i];
		if(v==fa) continue;
		dfs(v,u);
	}
}
void init(){
	for(int j=1;(1<<j)<=n;j++)
		for(int i=1;i<=n;i++)
			p[i][j]=p[p[i][j-1]][j-1];
}
inline int lca(int u,int v){
	if(d[u]<d[v]) swap(u,v);
	for(int i=20;i>=0;i--)
		if(d[p[u][i]]>=d[v]) u=p[u][i];
	if(u==v) return u;
	for(int i=20;i>=0;i--)
		if(p[u][i]!=p[v][i])
			u=p[u][i],v=p[v][i];
	return p[u][0];
}
void solve2(){
	dfs(1,0);
	init();
	cin>>m;
	for(int i=1;i<=m;i++){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(ox==0&&oy==0){
			if(s!=t){
				cout<<0<<endl;
				continue;
			}else{
				cout<<1<<endl;
				continue;
			}
		}
		if(ox+oy==1){
			cout<<1<<endl;
			continue;
		}
		cout<<d[s]+d[t]-2*d[lca(s,t)]+1<<endl;
	}
}
int f(int c,int a,int b){
	if(a==c){
		if(b==c) return 1;
		return 2;
	}
	if(b==c) return 2;
	if(a==b) return 1;
	return 3;
}
void solveA(){
	int x=0;
	for(int i=1;i<=n;i++)
		if(to[i].size()>to[x].size()) x=i;
	cin>>m;
	for(int i=1;i<=m;i++){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(ox+oy==0){
			if(s==t){
				cout<<1<<endl;
				continue;
			}
			if(s==x||t==x){
				if(r==1) cout<<0<<endl;
				if(r>=2) cout<<1<<endl;
				continue;
			}
			if(r<=2) cout<<0<<endl;
			if(r>=3) cout<<1<<endl;
			continue;
		}
		if(ox==1&&oy==1){
			if(s==t){
				if(f(x,s,t)<=r) cout<<1<<endl;
				else cout<<0<<endl;
				continue;
			}//s!=t
			if(s==x){
				int cnt=0;
				cnt+=(f(x,x,x)<=r);
				cnt+=(f(x,x,t)<=r);
				cnt+=(f(x,t,x)<=r);
				cnt+=(f(x,t,t)<=r);
				cout<<cnt<<endl;
				continue;
			}
			if(t==x){
				int cnt=0;
				cnt+=(f(x,x,x)<=r);
				cnt+=(f(x,s,x)<=r);
				cnt+=(f(x,x,s)<=r);
				cnt+=(f(x,s,s)<=r);
				cout<<cnt<<endl;
				continue;
			}
			int cnt=0;
			cnt+=(f(x,s,t)<=r);
			cnt+=(f(x,s,x)<=r);
			cnt+=(f(x,s,s)<=r);
			cnt+=(f(x,t,t)<=r);
			cnt+=(f(x,t,x)<=r);
			cnt+=(f(x,t,s)<=r);
			cnt+=(f(x,x,t)<=r);
			cnt+=(f(x,x,x)<=r);
			cnt+=(f(x,x,s)<=r);
			cout<<cnt<<endl;
			continue;
		}
		if(ox==0&&oy==1){
			if(s==t){
				if(f(x,s,t)<=r) cout<<1<<endl;
				else cout<<0<<endl;
				continue;
			}//s!=t
			if(s==x||t==x){
				int cnt=0;
				cnt+=(f(x,s,s)<=r);
				cnt+=(f(x,s,t)<=r);
				cout<<cnt<<endl;
				continue;
			}
			int cnt=0;
			cnt+=(f(x,s,s)<=r);
			cnt+=(f(x,s,t)<=r);
			cnt+=(f(x,s,x)<=r);
			cout<<cnt<<endl;
			continue;
		}
		if(ox==1&&oy==0){
			if(s==t){
				if(f(x,s,t)<=r) cout<<1<<endl;
				else cout<<0<<endl;
				continue;
			}//s!=t
			if(s==x||t==x){
				int cnt=0;
				cnt+=(f(x,s,t)<=r);
				cnt+=(f(x,t,t)<=r);
				cout<<cnt<<endl;
				continue;
			}
			int cnt=0;
			cnt+=(f(x,s,t)<=r);
			cnt+=(f(x,t,t)<=r);
			cnt+=(f(x,x,t)<=r);
			cout<<cnt<<endl;
			continue;
		}
	}
}
void solve(){
	
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	int c;
	cin>>c;
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		to[u].push_back(v);
		to[v].push_back(u);
	}
	if(c==1)
		solveA();
	else if(c==2)
		solve2();
	else
		solve();
	return 0;
}
