#include<bits/stdc++.h>

using namespace std;

int n,c; 

namespace ju{
	constexpr int maxn=1e5;
	int deg[maxn+5];
	int pos;
	
	int rnk(int root,int x){
		if(n==2){
			return 1;
		}
		else if(deg[root]!=1){
			if(x==root){
				return 1;
			}
			else{
				return 2;
			}
		}
		else{
			if(x==root){
				return 1;
			}
			else if(deg[x]!=1){
				return 2;
			}
			else{
				return 3;
			} 
		}
	}
	
	vector<int> road(int s,int t){
		vector<int> ret;
		if(n==2){
			ret.push_back(s);
			if(s!=t){
				ret.push_back(t);
			}
			return ret;
		}
		ret.push_back(s);
		if(s==t)
			return ret;
		if(deg[s]==1&&deg[t]==1){
			ret.push_back(pos);
		}
		ret.push_back(t);
		return ret;
	}
	
	void solve(){
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			deg[u]++;
			deg[v]++;
		}
		for(int i=1;i<=n;i++){
			if(deg[i]!=1){
				pos=i;
			}
		}
		int q;
		cin>>q;
		while(q--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			vector<int> v1=road(s,ox?t:s),v2=road(t,oy?s:t);
			int cnt=0;
			for(auto i:v1){
				for(auto j:v2){
					if(rnk(i,j)<=r){
						cnt++;
					}
				}
			}
			cout<<cnt<<"\n";
		}
	}
}

namespace rk1{
	constexpr int maxn=1e5;
	int n;
	vector<int> nxt[maxn+5];
	int fa[20][maxn+5];
	int deep[maxn+5];
	
	void dfs(int now){
		for(int i=1;i<20;i++){
			fa[i][now]=fa[i-1][fa[i-1][now]];
		}
		deep[now]=deep[fa[0][now]]+1;
		for(auto j:nxt[now]){
			if(j!=fa[0][now]){
				fa[0][j]=now;
				dfs(j);
			} 
		}
	}
	
	int lca(int u,int v){
		if(deep[u]<deep[v]){
			swap(u,v);
		}
		for(int i=19;i>=0;i--){
			if(deep[fa[i][u]]>=deep[v]){
				u=fa[i][u];
			}
		}
		if(u==v){
			return u;
		}
		for(int i=19;i>=0;i--){
			if(fa[i][u]!=fa[i][v]){
				u=fa[i][u];
				v=fa[i][v];
			}
		}
		return fa[0][u];
	}
	
	int dist(int u,int v){
		return deep[u]+deep[v]-2*deep[lca(u,v)];
	}
	
	void solve(){
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			nxt[u].push_back(v);
			nxt[v].push_back(u);
		}
		dfs(1);
		int q;
		cin>>q;
		while(q--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(ox==0&&oy==0){
				cout<<(s==t)<<"\n";
			}
			else if(ox==1&&oy==1){
				cout<<dist(s,t)+1<<"\n";
			}
			else{
				cout<<1<<"\n";
			}
		}
	}
}

namespace o0{
	constexpr int maxn=2000;
	
	vector<int> nxt[maxn+5];
	int mxdep[maxn+5][maxn+5];
	int rnk1[maxn+5][maxn+5];
	int n;
	int u[maxn+5];
	int v[maxn+5];
	vector<pair<int,int>> dton[maxn+5];
	
	void ddp(int now,int fa){
		mxdep[now][fa]=0;
		for(auto i:nxt[now]){
			if(i!=fa){
				ddp(i,now);
				mxdep[now][fa]=max(mxdep[now][fa],mxdep[i][now]);
			}
		}
		mxdep[now][fa]++;
	}
	
	int rcmp(int u1,int f1,int u2,int f2,bool debug=0){
		if(mxdep[u1][f1]!=mxdep[u2][f2]){
			if(mxdep[u1][f1]<mxdep[u2][f2])
				return -1;
			return 1;
		} 
		vector<int> son1;
		vector<int> son2;
		for(auto i:nxt[u1]){
			if(i!=f1){
				son1.push_back(i);
			}
		}
		for(auto i:nxt[u2]){
			if(i!=f2){
				son2.push_back(i);
			}
		}
		sort(son1.begin(),son1.end(),[&](int u,int v){
			return mxdep[u][u1]>mxdep[v][u1]||(mxdep[u][u1]==mxdep[v][u1]&&rnk1[u][u1]>rnk1[v][u1]);
		});
		sort(son2.begin(),son2.end(),[&](int u,int v){
			return mxdep[u][u2]>mxdep[v][u2]||(mxdep[u][u2]==mxdep[v][u2]&&rnk1[u][u2]>rnk1[v][u2]); 
		});
		for(int i=0;i<min(son1.size(),son2.size());i++){
			if(rnk1[son1[i]][u1]>rnk1[son2[i]][u2]){
				return 1;
			}
			else if(rnk1[son1[i]][u1]<rnk1[son2[i]][u2]){
				return -1;
			}
		}
		if(son1.size()<son2.size()){
			return -1;
		}
		else if(son1.size()==son2.size()){
			return 0;
		}
		else{
			return 1;
		}
	}
	
	bool cmp(pair<int,int> u,pair<int,int> v){
		return rcmp(u.first,u.second,v.first,v.second)==-1;
	}
	
	int rnk2[maxn+5][maxn+5];
	
	vector<pair<pair<int,int>,int>> vec;
	int r;
	
	void dfs2(int now,int fa){
		vec.push_back(make_pair(make_pair(mxdep[now][fa],rnk1[now][fa]),now));
		for(auto i:nxt[now]){
			if(i!=fa){
				dfs2(i,now);
			}
		}
	}
	
	void solve(){
		cin>>n;
		for(int i=1;i<n;i++){
			cin>>u[i]>>v[i];
			nxt[u[i]].push_back(v[i]);
			nxt[v[i]].push_back(u[i]);
		}
		for(int i=1;i<=n;i++){
			ddp(i,0);
		}
		for(int i=1;i<n;i++){
			dton[mxdep[u[i]][v[i]]].push_back(make_pair(u[i],v[i]));
			dton[mxdep[v[i]][u[i]]].push_back(make_pair(v[i],u[i]));
		}
		int cnt=0;
		for(int i=1;i<=n;i++){
			sort(dton[i].begin(),dton[i].end(),cmp);
			for(int j=0;j<dton[i].size();j++){
				if(j==0||rcmp(dton[i][j].first,dton[i][j].second,dton[i][j-1].first,dton[i][j-1].second)!=0){
					rnk1[dton[i][j].first][dton[i][j].second]=++cnt;
				}
				else{
					rnk1[dton[i][j].first][dton[i][j].second]=cnt;
				}
			}
		}
		for(int i=1;i<=n;i++){
			r=i;
			vec.clear();
			dfs2(i,0);
			sort(vec.begin(),vec.end(),greater<pair<pair<int,int>,int>>());
			int last=-1;
			for(int j=0;j<vec.size();j++){
				if(j!=0&&vec[j].first!=vec[j-1].first){
					last=j-1;
				}
				rnk2[i][vec[j].second]=last+2;
			}
		}
		int q;
		cin>>q;
		for(int i=1;i<=q;i++){
			int u,v,ox,oy,r;
			cin>>u>>v>>ox>>oy>>r;
			cout<<(rnk2[u][v]<=r)<<"\n";
		}
	}
}

signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(nullptr);
	cin>>c;
	if(c==1){
		ju::solve();
	}
	else if(c==2){
		rk1::solve();
	}
	else{
		o0::solve();
	}
}
