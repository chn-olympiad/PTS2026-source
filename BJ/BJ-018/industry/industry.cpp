#include<bits/stdc++.h>
using namespace std;

const int N=1e5;

int tid;
int n,m;
int u[N+5],v[N+5];
int s[N+5],t[N+5],ox[N+5],oy[N+5],rk[N+5];

namespace tt1{
	int du[N+5];
	int ct;
	int dep[N+5];
	int cnt[5];
	
	int ck(int x,int y,int kx){
		if(x==ct){
			dep[ct]=1;
			cnt[2]=0;
			cnt[1]=1;
			cnt[0]=n-1;
		}
		else{
			dep[x]=2;
			dep[ct]=1;
			cnt[2]=1;
			cnt[1]=1;
			cnt[0]=n-2;
		}
		int kk=1;
		for(int i=2;i>dep[y];--i){
			kk+=cnt[i];
		}
		dep[x]=0;
		dep[ct]=0;
		return (kk<=kx);
	}
	
	void solve(){
		for(int i=1;i<n;++i){
			++du[u[i]];
			++du[v[i]];
		}
		for(int i=1;i<=n;++i){
			if(du[i]==n-1){
				ct=i;
				break;
			}
		}
		for(int i=1;i<=m;++i){
			vector<int> px={},py={};
			int ans=0;
			if(ox[i]==0){
				px.push_back(s[i]);
			}
			else{
				px.push_back(s[i]);
				if(t[i]!=s[i]){
					px.push_back(t[i]);
					if(s[i]!=ct && t[i]!=ct){
						px.push_back(ct);
					}
				}
			}
			if(oy[i]==0){
				py.push_back(t[i]);
			}
			else{
				py.push_back(s[i]);
				if(t[i]!=s[i]){
					py.push_back(t[i]);
					if(s[i]!=ct && t[i]!=ct){
						py.push_back(ct);
					}
				}
			}
			for(int jx=0;jx<px.size();++jx){
				for(int jy=0;jy<py.size();++jy){
					ans+=ck(px[jx],py[jy],rk[i]);
				}
			}
			cout<<ans<<'\n';
		}
		return;
	}
}

namespace tt2{
	const int g=17;
	
	vector<int> mp[N+5];
	int dep[N+5];
	int fa[g+1][N+5];
	
	void dfs(int x,int fx){
		dep[x]=dep[fx]+1;
		fa[0][x]=fx;
		for(int i=1;i<=g;++i){
			fa[i][x]=fa[i-1][fa[i-1][x]];
		}
		for(int i=0;i<mp[x].size();++i){
			if(mp[x][i]==fx){
				continue;
			}
			dfs(mp[x][i],x);
		}
		return;
	}
	
	int LCA(int x,int y){
		if(dep[x]<dep[y]){
			swap(x,y);
		}
		for(int i=g;i>=0;--i){
			if(dep[fa[i][x]]>=dep[y]){
				x=fa[i][x];
			}
		}
		if(x==y){
			return x;
		}
		for(int i=g;i>=0;--i){
			if(fa[i][x]!=fa[i][y]){
				x=fa[i][x];
				y=fa[i][y];
			}
		}
		return fa[0][x];
	}
	
	void solve(){
		for(int i=1;i<n;++i){
			mp[u[i]].push_back(v[i]);
			mp[v[i]].push_back(u[i]);
		}
		dfs(1,0);
		for(int i=1;i<=m;++i){
			if(s[i]==t[i]){
				cout<<"1\n";
				continue;
			}
			if(ox[i]+oy[i]==0){
				cout<<"0\n";
			}
			else if(ox[i]+oy[i]==1){
				cout<<"1\n";
			}
			else{
				cout<<dep[s[i]]+dep[t[i]]-2*dep[LCA(s[i],t[i])]+1<<'\n';
			}
		}
		return;
	}
}

namespace tt3{
	const int MAX=10;
	const int no=-100;
	
	vector<int> mp[MAX+5];
	int dep[MAX+5],f[MAX+5];
	
	void dfs(int x,int fx){
		f[x]=fx;
		dep[x]=1;
		for(int i=0;i<mp[x].size();++i){
			if(mp[x][i]==fx){
				continue;
			}
			dfs(mp[x][i],x);
			dep[x]=max(dep[x],dep[mp[x][i]]+1);
		}
		return;
	}
	
	int cp[MAX+5][MAX+5];
	
	bool cmpx(int x,int y){
		return (cp[x][y]==1);
	}
	
	int cmp(int x,int y){//x>y?
		if(x==y){
			return 0;
		}
		if(dep[x]>dep[y]){
			return 1;
		}
		if(dep[x]<dep[y]){
			return -1;
		}
		if(cp[x][y]!=no){
			return cp[x][y];
		}
		vector<int> vx={},vy={};
		for(int i=0;i<mp[x].size();++i){
			if(mp[x][i]!=f[x]){
				continue;
			}
			vx.push_back(mp[x][i]);
		}
		for(int i=0;i<mp[y].size();++i){
			if(mp[y][i]!=f[y]){
				continue;
			}
			vy.push_back(mp[y][i]);
		}
		for(int i=0;i<mp[x].size();++i){
			for(int j=i+1;j<mp[x].size();++j){
				if(mp[x][i]==f[x] || mp[x][j]==f[x]){
					continue;
				}
				cmp(mp[x][i],mp[x][j]);
			}
		}
		for(int i=0;i<mp[y].size();++i){
			for(int j=i+1;j<mp[y].size();++j){
				if(mp[y][i]==f[y] || mp[y][j]==f[y]){
					continue;
				}
				cmp(mp[y][i],mp[y][j]);
			}
		}
		sort(vx.begin(),vx.end(),cmpx);
		sort(vy.begin(),vy.end(),cmpx);
		cp[y][x]=-cp[x][y];
		return cp[x][y];
	}
	
	void solve(){
		for(int i=1;i<n;++i){
			mp[u[i]].push_back(v[i]);
			mp[v[i]].push_back(u[i]);
		}
		for(int i=1;i<=m;++i){
			for(int j=1;j<=n;++j){
				for(int k=1;k<=n;++k){
					cp[i][j]=0;
				}
			}
			dfs(s[i],0);
			int kk=1;
			for(int j=1;j<=n;++j){
				if(cmp(j,t[i])==1){
					++kk;
				}
			}
			cout<<(kk<=rk[i])<<'\n';
		}
		return;
	}
}

int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>tid>>n;
	for(int i=1;i<n;++i){
		cin>>u[i]>>v[i];
	}
	cin>>m;
	for(int i=1;i<=m;++i){
		cin>>s[i]>>t[i]>>ox[i]>>oy[i]>>rk[i];
	}
	if(tid==1){
		tt1::solve();
	}
	if(tid==2){
		tt2::solve();
	}
	if(5<=tid && tid<=6){
		tt3::solve();
	}
	return 0;
}//answer 16pts
