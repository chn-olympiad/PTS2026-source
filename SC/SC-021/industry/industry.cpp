#include<bits/stdc++.h>
#define pb emplace_back
#define pii  pair<int,int> 
using namespace std;
const int N=1e5+10;
int c,n,q,d[N],fa[N],dep[N];
vector<int>e[N];
inline void dfs(int u){
	dep[u]=dep[fa[u]]+1;
	for(int v:e[u]){
	  if(v==fa[u])continue;
	  fa[v]=u;
	  dfs(v);
	}
}
namespace subtask1{
	inline int check(int x,int y,int k){
	  int rnk;
	  if(d[x]==n-1){
		if(y==x)rnk=1;
		else rnk=2;
	  }
	  else{
		if(y==x)rnk=1;
		else if(d[y]==n-1)rnk=2;
		else rnk=3;
	  }
	  return rnk<=k;
	}
	inline void solve(){
	  int s,t,opt1,opt2,k;
	  cin>>q;
	  while(q--){
		cin>>s>>t>>opt1>>opt2>>k;
		int u=s,v=t;
		vector<int>vec;
		vec.pb(u),vec.pb(v);
		while(u!=v){
		  vec.pb(u),vec.pb(v);
		  if(dep[u]>dep[v])u=fa[u];
		  else v=fa[v];
		}
		vec.pb(u),vec.pb(v);
		sort(vec.begin(),vec.end());
		vec.resize(unique(vec.begin(),vec.end())-vec.begin());
		int ans=0;
		if(opt1){
		  for(int x:vec){
			if(opt2){
			  for(int y:vec)
				ans+=check(x,y,k);
			}
			else ans+=check(x,t,k);
		  }
		}
		else{
		  if(opt2){
			for(int y:vec)
			  ans+=check(s,y,k);
		  }
		  else ans+=check(s,t,k);
		}
		cout<<ans<<"\n";
	  }
	}
}
namespace subtask2{
	bitset<N>use;
	inline void solve(){
	  cin>>q;
	  int s,t,opt1,opt2,k;
	  while(q--){
		cin>>s>>t>>opt1>>opt2>>k;
		int ans=0;
		if(opt1){
		  int u=s,v=t;
		  use[u]=use[v]=1;
		  while(u!=v){
			if(dep[u]>dep[v])u=fa[u];
			else v=fa[v];
			use[u]=use[v]=1;
		  }
		  use[u]=use[v]=1;
		}
		else use[s]=1;
		if(opt2){
		  int u=s,v=t;
		  if(use[u])++ans,use[u]=0;
		  if(use[v])++ans,use[v]=0;
		  while(u!=v){
			if(dep[u]>dep[v])u=fa[u];
			else v=fa[v];
			if(use[u])++ans,use[u]=0;
			if(use[v])++ans,use[v]=0;
		  }
		  if(use[u])++ans,use[u]=0;
		  if(use[v])++ans,use[v]=0;
		}
		else if(use[t])++ans;
		if(opt1){
		  int u=s,v=t;
		  use[u]=use[v]=0;
		  while(u!=v){
			if(dep[u]>dep[v])u=fa[u];
			else v=fa[v];
			use[u]=use[v]=0;
		  }
		  use[u]=use[v]=0;
		}
		else use[s]=0;
		cout<<ans<<"\n";
	  }
	}
}
namespace subtask3{
	int len[N],p[N],rnk[N];
	vector<int>vec[N];
	inline void dfs2(int u,int fa){
	  len[u]=0;
	  for(int v:e[u]){
		if(v==fa)continue;
		dfs2(v,u);
		len[u]=max(len[u],len[v]+1);
		vec[u].pb(v);
	  }
	}
	inline void solve(){
	  cin>>q;
	  int s,t,opt1,opt2,k;
	  for(int i=1;i<=n;++i)p[i]=i;
	  while(q--){
		cin>>s>>t>>opt1>>opt2>>k;
		for(int i=1;i<=n;++i)vec[i].clear();
		dfs2(s,0);
		sort(p+1,p+1+n,[&](int x,int y){return len[x]<len[y];});
		int now=0;
		for(int l=1;l<=n;++l){
		  int r=l;
		  while(len[p[r+1]]==len[p[l]])++r;
		  for(int i=l;i<=r;++i){
			for(int j=0;j<(int)vec[p[i]].size();++j)
			  vec[p[i]][j]=rnk[vec[p[i]][j]];
			sort(vec[p[i]].begin(),vec[p[i]].end(),greater<int>());
		  }
		  sort(p+l,p+r+1,[&](int x,int y){return vec[x]<vec[y];});
		  for(int i=l;i<=r;++i){
			++now;
			if(vec[p[i]]==vec[p[i-1]])rnk[p[i]]=rnk[p[i-1]];
			else rnk[p[i]]=now;
		  }
		  l=r;
		}
		int cnt=1;
		for(int i=1;i<=n;++i)cnt+=(rnk[i]>rnk[t]);
		cout<<(cnt<=k)<<"\n";
	  }
	}
}
signed main(){
//	system("fc /W industry.out industry12.ans");
//	return 0;
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>n;
	int u,v;
	for(int i=1;i<n;++i){
	  cin>>u>>v;
	  e[u].pb(v);
	  e[v].pb(u);
	  ++d[u];
	  ++d[v];
	}
	dfs(1);
	if(c==1)subtask1::solve();
	else if(c==2)subtask2::solve();
	else subtask3::solve();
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