#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
using namespace std;
typedef long long ll;
const int MAXN=1e5+5;
#define cin lskdjf
#define cout sdfsdf
ifstream cin("industry.in");
ofstream cout("industry.out");
int tc;
int n;
vector<int>adj[MAXN];
namespace SubA{
	void Do(){
		int rt;
		rep(i,1,n){
			if(adj[i].size()==n-1){
				rt=i;
			}
		}
		int Q;
		cin>>Q;
		rep(i,1,Q){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			// cout<<s<<" "<<t<<" "<<ox<<" "<<oy<<" "<<r<<"\n";
			vector<int>X,Y;
			X.push_back(s);
			if(ox==1){
				if(s!=t){
					X.push_back(t);
				}
				if(s!=t&&s!=rt&&t!=rt){
					X.push_back(rt);
				}
			}
			Y.push_back(t);
			if(oy==1){
				if(s!=t){
					Y.push_back(s);
				}
				if(s!=t&&s!=rt&&t!=rt){
					Y.push_back(rt);
				}
			}
			int ans=0;
			for(auto x:X){
				for(auto y:Y){
					if(x==y){
						ans++;
						continue;
					}
					int R;
					if(x==rt||y==rt){
						R=2;
					}else{
						R=3;
					}
					ans+=(R<=r);
				}
			}
			cout<<ans<<"\n";
		}
	}
}
int st[17][MAXN],dep[MAXN],dfn[MAXN],dfntot;
void dfs(int u,int f){
	dfn[u]=++dfntot;
	st[0][dfntot]=f;
	dep[u]=dep[f]+1;
	for(auto v:adj[u]){
		if(v==f){
			continue;
		}
		dfs(v,u);
	}
}
#define gin(x,y) (dfn[x]<dfn[y]?x:y)
int lca(int u,int v){
	if(u==v){
		return u;
	}
	u=dfn[u],v=dfn[v];
	if(u>v){
		swap(u,v);
	}
	u++;
	int j=__lg(v-u+1);
	return gin(st[j][u],st[j][v-(1<<j)+1]);
}
namespace SubB{
	void Do(){
		int Q;
		cin>>Q;
		rep(i,1,Q){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			// cout<<s<<" "<<t<<" "<<ox<<" "<<oy<<" "<<r<<"\n";
			if(ox==0&&oy==0&&s!=t){
				cout<<0<<"\n";
				continue;
			}
			if(ox==0||oy==0){
				cout<<1<<"\n";
				continue;
			}
			cout<<dep[s]+dep[t]-2*dep[lca(s,t)]+1<<"\n";
		}
	}
}
namespace Sub56{
	string s[2005];
	void dfs(int u,int f){
		s[u].clear();
		if(adj[u].size()==1&&f!=0){
			s[u]="1";
			return;
		}
		for(auto v:adj[u]){
			if(v!=f){
				dfs(v,u);
			}
		}
		sort(adj[u].begin(),adj[u].end(),[](int x,int y){
			return s[x]>s[y];
		});
		for(auto v:adj[u]){
			if(v==f){
				continue;
			}
			s[u]+=s[v];
		}
		s[u]="2"+s[u]+"0";
	}
	void Do(){
		int Q;
		cin>>Q;
		rep(i,1,Q){
			int S,t,ox,oy,r;
			cin>>S>>t>>ox>>oy>>r;
			dfs(S,0);
			int R=1;
			// cout<<s[t]<<"\n";
			rep(j,1,n){
				R+=(s[j]>s[t]);			
			}
			cout<<(R<=r)<<"\n";
		}
	}
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>tc>>n;
	rep(i,1,n-1){
		int u,v;
		cin>>u>>v;
		adj[u].push_back(v);
		adj[v].push_back(u);
	}
	dfs(1,0);
	rep(j,1,__lg(n)){
		rep(i,1,n-(1<<j)+1){
			st[j][i]=gin(st[j-1][i],st[j-1][i+(1<<(j-1))]);
		}
	}
	if(tc==1){
		SubA::Do();
	}
	if(tc==2){
		SubB::Do();
	}
	if(tc==5||tc==6||tc==7||tc==8){
		Sub56::Do();
	}
	return 0;
}