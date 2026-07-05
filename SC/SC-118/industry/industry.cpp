#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int c,n,m,f[N][20],dep[N];
__int128 sz[N],sum[N];
vector<int>son[N];
void dfs(int x,int fa){
	dep[x]=dep[fa]+1;
	f[x][0]=fa;
	for(int i=1;i<20;i++){
		f[x][i]=f[f[x][i-1]][i-1];
	}
	for(int i=0;i<son[x].size();i++){
		if(son[x][i]==fa){
			continue;
		}
		dfs(son[x][i],x);
	}
}
int lca(int x,int y){
	if(dep[x]<dep[y]){
		swap(x,y);
	}
	for(int i=19;i>=0;i--){
		if(dep[f[x][i]]>=dep[y]){
			x=f[x][i];
		}
	}
	if(x==y){
		return x;
	}
	for(int i=19;i>=0;i--){
		if(f[x][i]!=f[y][i]){
			x=f[x][i];
			y=f[y][i];
		}
	}
	return f[x][0];
}
void dfs2(int x,int fa){
	sum[x]=0;
	sz[x]=1;
	for(int i=0;i<son[x].size();i++){
		if(son[x][i]==fa){
			continue;
		} 
		dfs2(son[x][i],x);
		sum[x]+=sum[son[x][i]]*2;
		if(!sum[son[x][i]]){
			sum[x]++;
		}
		sz[x]+=sz[son[x][i]];
	}
}
int solve(int x,int y,int r){
	dfs2(x,0);
	__int128 s=sum[y];
	sort(sum+1,sum+n+1);
	if(sum[n-r+1]<=s){
		return 1;
	}
	return 0;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		son[u].push_back(v);
		son[v].push_back(u); 
	}
	cin>>m;
	if(c==1){
		int rt=1;
		for(int i=1;i<=n;i++){
			if(son[i].size()>1){
				rt=i;
			}
		}
		while(m--){
			int s,t,ox,oy,r;
			vector<int>x,y;
			cin>>s>>t>>ox>>oy>>r;
			x.push_back(s);
			if(ox){
				x.push_back(t);
				if(s!=rt&&t!=rt){
					x.push_back(rt);
				}
			}
			y.push_back(t);
			if(oy){
				y.push_back(s);
				if(s!=rt&&t!=rt){
					y.push_back(rt);
				}
			}
			int ans=0;
			for(int i=0;i<x.size();i++){
				for(int j=0;j<y.size();j++){
					if(x[i]==rt){
						if(y[j]==x[i]&&r>=1){
							ans++;
						}
						else if(r>=2){
							ans++;
						}
					}
					else{
						if(y[j]==x[i]&&r>=1){
							ans++;
						}
						else if(y[j]==rt&&r>=2){
							ans++;
						}
						else if(r>=3){
							ans++;
						}
					}
				}
			}
			cout<<ans<<"\n";
		}
	}
	if(c==2){
		dfs(1,0);
		while(m--){
			int s,t,ox,oy,r,ans=0;
			cin>>s>>t>>ox>>oy>>r;
			if(ox==0&&oy==0){
				if(s==t){
					ans=1;
				}
			}
			if(ox==0&&oy==1){
				ans=1;
			}
			if(ox==1&&oy==0){
				ans=1;
			}
			if(ox==1&&oy==1){
				int z=lca(s,t);
				ans=dep[s]-dep[z]+1+dep[t]-dep[z];
			}
			cout<<ans<<"\n";
		}
	}
	if(5<=c&&c<=11){
		while(m--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			cout<<solve(s,t,r)<<"\n";
		}
	}
	return 0;
}