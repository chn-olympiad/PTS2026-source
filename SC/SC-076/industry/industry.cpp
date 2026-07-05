#include<bits/stdc++.h>
using namespace std;
const int N=2e5+5,INF=2e9,mod=998244353;
#define rep(i,l,r)	for(int i=(l);i<=(r);i++)
#define atrep(i,l,r)	for(int i=(r);i>=(l);i--)
namespace juhua{
	vector<int>G[N];
	int d[N];
	int fa[N];
	void dfs(int u,int fat){
		for(auto v:G[u]){
			if(v==fat)	continue;
			fa[v]=u;
			dfs(v,u);
		}
	}
	int n;
	int maxn=0,rt=0;
	bool check(int x,int y,int k){
		if(x==rt){
			if(y==rt)	return 1;
			else if(k>=2) return 1;
			else return 0;
		}else{
			if(y==x){
				return 1;
			}else if(y==rt){
				if(k>=2){
					return 1;
				}else return 0;
			}else{
				if(k>=3) return 1;
				return 0;
			}
		}
	}
	void solve(){
		cin>>n;
		rep(i,1,n-1){
			int a,b;
			cin>>a>>b;
			G[a].push_back(b);
			G[b].push_back(a);
			d[a]++,d[b]++;
		}
		rep(i,1,n)	maxn=max(maxn,d[i]);
		rep(i,1,n)	if(maxn==d[i])	rt=i;
		dfs(rt,0);
		int q;
		cin>>q;
		rep(i,1,q){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			vector<int>L,R;
			if(ox==1){
				int tmps=s;
				while(tmps!=rt){
					L.push_back(tmps);
					tmps=fa[tmps];
				}
				int tmpt=t;
				while(tmpt!=rt){
					L.push_back(tmpt);
					tmpt=fa[tmpt];
				}
				L.push_back(rt);
			}else{
				L.push_back(s);
			}
			if(oy==1){
				int tmps=s;	
				while(tmps!=rt){
					R.push_back(tmps);
					tmps=fa[tmps];
				}
				int tmpt=t;
				while(tmpt!=rt){
					R.push_back(tmpt);
					tmpt=fa[tmpt];
				}
				R.push_back(rt);
			}else{
				R.push_back(t);
			}
			int res=0;
			for(auto nowl:L){
				for(auto nowr:R){
//					cout<<nowl<<" "<<nowr<<" "<<check(nowl,nowr,r)<<endl;
					res+=check(nowl,nowr,r);
				}
			}
			cout<<res<<"\n";
		}
	}
}
namespace r1{
	vector<int>G[N];
	int fa[N][24],dep[N];
	void dfs(int u,int fat){
		fa[u][0]=fat;
		for(auto v:G[u]){
			if(v==fat)	continue;
			dep[v]=dep[u]+1;
			dfs(v,u);
		}
	}
	void init(int n){
		rep(k,1,22){
			rep(i,1,n){
				fa[i][k]=fa[fa[i][k-1]][k-1];
			}
		}
	}
	int lca(int x,int y){
		if(x==y)	return x;
		if(dep[x]<dep[y])	swap(x,y);
		atrep(i,0,22)	if(dep[fa[x][i]]>=dep[y])	x=fa[x][i];
		if(x==y)	return x;
		atrep(i,0,22)	if(fa[x][i]!=fa[y][i]&&fa[x][i]!=0&&fa[y][i]!=0)	x=fa[x][i],y=fa[y][i];
//		cout<<x<<" ";
		return fa[x][0];
	}
	void solve(){
		int n;
		cin>>n;
		rep(i,1,n-1){
			int a,b;
			cin>>a>>b;
			G[a].push_back(b);
			G[b].push_back(a);
		}
		int q;
		cin>>q;
		dep[1]=1;
		dfs(1,0);
		init(n);
//		rep(i,1,n)	cout<<fa[i][0]<<" ";
		rep(i,1,q){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(ox==0&&oy==0){
				if(s!=t)	cout<<0<<endl;
				else cout<<1<<endl;
			}else if(ox==0&&oy==1){
				cout<<1<<endl;
			}else if(ox==1&&oy==0){
				cout<<1<<endl;
			}else{
				int z=lca(s,t);
//				cout<<z<<endl;
				cout<<dep[s]+dep[t]-2*dep[z]+1<<endl;
			}
		}
	}
}
namespace baoli{
	int n;
	const int M=205;
	vector<int>G[N];
	int dp[M][M];
	string str[M];
	void dfs(int rt,int u,int fa){
		int lef=1;
		vector<string>p;
		for(auto v:G[u]){
			if(v==fa)	continue;
			lef=0;
			dfs(rt,v,u);
			p.push_back(str[v]);
		}
		if(lef){
			str[u]="a";
			return;
		}
		sort(p.begin(),p.end(),[&](string s,string t){
			return s>t;
		});
		str[u]+='b';
		for(auto it:p){
			str[u]+=it;
		}
		str[u]+='b';
	}
	void solve(){
		cin>>n;
		rep(i,1,n-1){
			int a,b;
			cin>>a>>b;
			G[a].push_back(b);
			G[b].push_back(a);
		}
		rep(i,1,n){
			rep(j,1,n)	str[j]="";
			dfs(i,i,0);
//			if(i==8){
//				rep(j,1,n){
//					cout<<str[j]<<endl;
//				}
//			}
			vector<pair<string,int>>p;
			rep(j,1,n)	p.push_back({str[j],j});
			sort(p.begin(),p.end(),[&](pair<string,int>L,pair<string,int>R){
				return L.first>R.first;
			});
			int rk=1;
			for(int j=0;j<n;j++){
				if(j==0){
					dp[i][p[j].second]=1;
				}else{
					if(p[j].first!=p[j-1].first){
						rk++;
					}
					dp[i][p[j].second]=rk;
				}
			}
		}
		int q;
		cin>>q;
		rep(i,1,q){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(dp[s][t]<=r){
				cout<<1<<endl;
			}else cout<<0<<endl;
		}
	}
	
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	int c;
	cin>>c;
	if(c==1){
		juhua::solve();
	}else if(c==2){
		r1::solve();
	}else{
		baoli::solve();
	}
}
/*
2
3
1 2
2 3
6
1 2 1 1 2
1 3 1 1 2
2 3 1 1 2
2 1 1 1 2
3 1 1 1 2
3 2 1 1 2

*/