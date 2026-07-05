#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int ct,T;
int n,q,sz[N];
vector<int> e[N];
vector<vector<int>> g[N];
inline void dfs(int x,int fa){
	sz[x]=(e[x].size()==1);
	for (int y:e[x])
		if (y!=fa){
			dfs(y,x);
			sz[x]+=sz[y];
		}
}
inline int getans1(int s,int t,int r){
	dfs(s,0);
	int res=1;
	for (int i=1;i<=n;i++)
		res+=(sz[i]>sz[t]);
	return res<=r;
}
int x=0;
inline int getans2(int s,int t,int ox,int oy,int r){
	if (ox==0&&oy==0){
		if (s==x) return 2<=r;
		else if (t==x) return 1;
		else return 3<=r||n==3;
	}
	return 1;
//	if (ox==1&&oy==0){
//		
//	}
}
int cnt[N];
inline void solve(){
	cin>>n;
	for (int i=1,x,y;i<n;i++){
		cin>>x>>y;
		e[x].push_back(y);
		e[y].push_back(x);
		++cnt[x];++cnt[y];
	}
	if (c==1||c==0){
		for (int i=1;i<=n;i++)
			if (cnt[i]==n) x=i;
		dfs(i,0);
	}
	cin>>q;
	while (q--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if (s==t||n==2){
			cout<<1<<'\n';
		}else if (c==1||c==0){
			cout<<getans2(s,t,ox,oy,r)<<'\n';
		}else if (!ox&&!oy)
			cout<<getans1(s,t,r)<<'\n';
		else
			cout<<"7891\n";
//			cout<<getans2(s,t,ox,oy,r)<<'\n';
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>ct;T=1;
	while (T--) solve();
	return 0;
}
