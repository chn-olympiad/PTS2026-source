#include<bits/stdc++.h>
using namespace std;

const int N=1e5+5;
int id,s,t,x,y,dep[N],fa[18][N],n,m,ans,op,root,flag;
vector<int>a,b; 
vector<int>E[N];
inline void work(vector<int>&v,int s,int t,int op,int flag){	
	v.clear();
	if(s==t) v.push_back(s);
	else{
		if(op){
			v.push_back(s),v.push_back(t);
			if(s!=root&&t!=root) v.push_back(root);			
		}
		else if(flag==1) v.push_back(s);
		else v.push_back(t);
	} 
}
inline int f(int x,int y){
	if(x==y) return 1;
	if(y==root) return 2;
	return 3-(root==x);
}
void dfs(int now,int f){
	fa[0][now]=f,dep[now]=dep[f]+1;
	for(int i=1;i<=17;++i) fa[i][now]=fa[i-1][fa[i-1][now]];
	for(int i:E[now]){
		if(i!=f){
			dfs(i,now);
		}
	} 
}
inline int lca(int x,int y){
	if(dep[x]<dep[y]) swap(x,y);
	for(int i=17;~i;--i) if(dep[fa[i][x]]>=dep[y]) x=fa[i][x];
	if(x==y) return x;
	for(int i=17;~i;--i){
		if(fa[i][x]!=fa[i][y]) x=fa[i][x],y=fa[i][y];
	}
	return fa[0][x];
}
inline int dis(int x,int y){
	return dep[x]+dep[y]-2*dep[lca(x,y)]+1;
}
inline void solve(){
	cin>>n;
	if(id==1){
		cin>>root>>s;
		for(int i=2;i<n;++i){
			cin>>x>>y;
			if(x!=root&&y!=root) root=s;
		}
		cin>>m;
		while(m--){
			cin>>s>>t>>op>>flag>>x;
			work(a,s,t,op,1);
			work(b,s,t,flag,2);
			for(int i:a)
				for(int j:b) ans+=(f(i,j)<=x);
			cout<<ans<<'\n',ans=0;
		}
	}
	else if(id==2){
		for(int i=1;i<n;++i){
			cin>>x>>y;
			E[x].push_back(y);
			E[y].push_back(x);
		}
		dfs(1,0);
		cin>>m;
		while(m--){
			cin>>s>>t>>op>>flag>>x;
			if(op==0&&flag==0) cout<<(s==t)<<'\n';
			else if(op==0||flag==0) cout<<"1\n";
			else cout<<dis(s,t)<<'\n';
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	int temp;
	cin>>id;
	temp=1;
	while(temp--) solve();
	return 0;
} 
/*

*/
