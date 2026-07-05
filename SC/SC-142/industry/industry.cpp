#include<bits/stdc++.h>
using namespace std;
const int N=2e3+5,M=1e5+5;;
vector<int> G[N];
int c,n,m,ox,oy,s,t,r,dp[N][N],dep[M],bz[M][25];
void dfs1(int r,int u,int fa,int k){
	for(int i=0;i<G[u].size();i++){
		int v=G[u][i];
		if(v==fa){
			continue;
		}
		if(G[v].size()==1 && v!=r){
			dp[r][v]=k;
		}
		dfs1(r,v,u,k);
	}
	return ;
}
void dfs(int r,int u,int fa){
	for(int i=0;i<G[u].size();i++){
		int v=G[u][i];
		if(v==fa){
			continue;
		}
		dfs(r,v,u);
		if(G[v].size()==1 && v!=r){
			dp[r][u]+=dp[r][v];
		}
		else {
			dp[r][u]+=2*dp[r][v];
		}
	}
	return ;
}
int f(int n){
	return (int)log2(n);
}
void dfs2(int u,int fa){
	dep[u]=dep[fa]+1;
	bz[u][0]=fa;
	for(int i=1;i<=f(dep[u]);i++){
		bz[u][i]=bz[bz[u][i-1]][i-1];
	}
	for(int i=0;i<G[u].size();i++){
		int v=G[u][i];
		if(v==fa){
			continue;
		}
		dfs2(v,u);
	}
	return ;
}
int LCA(int a,int b){
	if(dep[a]>dep[b]){
		swap(a,b);
	}
	while(dep[b]!=dep[a]){
		b=bz[b][f(dep[b]-dep[a])];
	}
	if(a==b){
		return a;
	}
	for(int i=f(dep[a]);i>=0;i--){
		if(bz[a][i]!=bz[b][i]){
			a=bz[a][i];
			b=bz[b][i];
		}
	}
	return bz[a][0];
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>n;
	for(int i=1;i<=n-1;i++){
		int u,v;
		cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	if(c==1){
		cin>>m;
		while(m--){
			cin>>s>>t>>ox>>oy>>r;
			if(s==t){
				cout<<"1\n";
				continue;
			}
			if(G[s].size()!=1 || G[t].size()!=1){
				if(r==1){
					if(ox!=0 && oy!=0){
						cout<<"2\n";
						continue;
					}
					if(ox==0 && oy==0){
						cout<<"0\n";
						continue;
					}
					cout<<"1\n";
				} 
				else if(r>=2){
					if(ox!=0 && oy!=0){
						cout<<"4\n";
						continue;
					}
					if(ox==0 && oy==0){
						cout<<"1\n";
						continue;
					}
					cout<<"2\n";
				}
				continue;
			}
			if(r==1){
				if(ox!=0 && oy!=0){
					cout<<"3\n";
					continue;
				}
				if(ox==0 && oy==0){
					cout<<"0\n";
					continue;
				}
				cout<<"1\n";
			}
			else if(r==2){
				if(ox!=0 && oy!=0){
					cout<<"7\n";
					continue;
				}
				if(ox==0 && oy==0){
					cout<<"0\n";
					continue;
				}
				cout<<"2\n";
			}
			else {
				if(ox!=0 && oy!=0){
					cout<<"9\n";
					continue;
				}
				if(ox==0 && oy==0){
					cout<<"1\n";
					continue;
				}
				cout<<"3\n";
			}
		}
		return 0;
	}
	else if(c==2){
		dep[1]=1;
		dfs2(1,0);
		cin>>m;
		while(m--){
			cin>>s>>t>>ox>>oy>>r;
			if(ox==0 || oy==0){
				cout<<"1\n";
			}
			int pub=LCA(s,t),ans;
			ans=dep[s]+dep[t]-dep[pub]*2+1;
			cout<<ans<<"\n";
		}
		return 0;
	}
	for(int i=1;i<=n;i++){
		dfs1(i,i,0,1);
	}
	for(int i=1;i<=n;i++){
		dfs(i,i,0);
	}
	for(int i=1;i<=n;i++){
		dfs1(i,i,0,0);
	}
	cin>>m;
	while(m--){
		cin>>s>>t>>ox>>oy>>r;
		int num=dp[s][t],cnt=0;
		for(int i=1;i<=n;i++){
			if(dp[s][i]>num){
				cnt++;
			}
		}
		if(cnt<r){
			cout<<"1\n";
			continue;
		}
		cout<<"0\n";
	}
	return 0;
}