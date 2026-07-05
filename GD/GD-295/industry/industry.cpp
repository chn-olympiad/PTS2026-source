#include<bits/stdc++.h>
using namespace std;
vector<int> G[100005];
int dep[100005];
int f[100005][25];
int lca(int x,int y){
	if(dep[x]<dep[y]) swap(x,y);
	for(int i=20;i>=0;i--){
		if(dep[x]-(1<<i)>=dep[y]) x=f[x][i];
	}
	if(x==y) return x;
	for(int i=20;i>=0;i--){
		if(f[x][i]!=f[y][i]) x=f[x][i],y=f[y][i];
	}
	return f[x][0];
}
void dfs(int u,int fa){
	dep[u]=dep[fa]+1;
	f[u][0]=fa;
	for(int i=1;i<=20;i++){
		f[u][i]=f[f[u][i-1]][i-1];
	}
	for(auto v:G[u]){
		if(v==fa) continue;
		dfs(v,u);
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c,n;
	cin>>c>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	if(c==1){
		int idx=-1;
		if(G[1].size()==1) idx=G[1][0];
		else idx=1;
		int q;
		cin>>q;
		while(q--){
			int s,t,x,y,r;
			cin>>s>>t>>x>>y>>r;
			vector<int> ch1;
			vector<int> ch2;
			if(idx==s && idx==t){
				ch1.push_back(s);
				ch2.push_back(t);
			}
			else if(idx==s || idx==t){
				if(x==1){
					ch1.push_back(s);
					ch1.push_back(t);
				}
				else ch1.push_back(s);
				if(y==1){
					ch2.push_back(s);
					ch2.push_back(t);
				}
				else ch2.push_back(t);
			}
			else{
				if(x==1){
					ch1.push_back(s);
					ch1.push_back(idx);
					ch1.push_back(t);
				}
				else ch1.push_back(s);
				if(y==1){
					ch2.push_back(s);
					ch2.push_back(idx);
					ch2.push_back(t);
				}
				else ch2.push_back(t);
			}
			int cnt=0;
			for(auto u:ch1){
				for(auto v:ch2){
					if(u==idx){
						if(v==idx) cnt++;
						else cnt+=(r>=2);
					}
					else{
						if(u==v) cnt++;
						else if(v==idx) cnt+=(r>=2);
						else cnt+=(r>=3);
					}
				}
			}
			cout<<cnt<<'\n';
		}
	}
	if(c==2){
		dfs(1,0);
		int q;
		cin>>q;
		while(q--){
			int s,t,x,y,r;
			cin>>s>>t>>x>>y>>r;
			if(x==1 && y==1){
				cout<<dep[s]+dep[t]-2*dep[lca(s,t)]+1<<'\n';
			}
			else if(x==1 || y==1 || s==t){
				cout<<"1\n";
			}
			else cout<<"0\n";
		}
	}
} 
