#include<bits/stdc++.h>
using namespace std;
#define MAXN 2005
int n;
vector<int>e[MAXN];
vector<int>g[MAXN],g2[MAXN];
int ans[MAXN][MAXN];
vector<int>ins;
int d[MAXN],rk[MAXN];
void dfs(int u,int f){
	for(auto v:e[u])if(v!=f){
		dfs(v,u);
		g[v].emplace_back(u);
		++d[u];
	}
}
bool find_path(int u,int f,int t,vector<int>&p){
	if(u==t){
		p.emplace_back(u);
		return true;
	}
	for(auto v:e[u])if(v!=f){
		if(find_path(v,u,t,p)){
			p.emplace_back(u);
			return true;
		}
	}
	return false;
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int c;cin>>c>>n;
	for(int i=1,u,v;i<n;++i){
		cin>>u>>v;
		e[u].emplace_back(v);
		e[v].emplace_back(u);
	}
	queue<int>q;
	for(int uu=1;uu<=n;++uu){
		for(int j=1;j<=n;++j)g[j].clear(),g2[j].clear(),rk[j]=-1;
		dfs(uu,0);
		for(int j=1;j<=n;++j)if(!d[j]){
			q.push(j);
			rk[j]=1;
		}
		int u;
		vector<int>res;
		while(!q.empty()){
			u=q.front();q.pop();
			for(auto v:g[u]){
				g2[v].emplace_back(u);
				--d[v];
				if(!d[v])q.push(v);
			}
			if(rk[u]==1){
				res.emplace_back(u);
			}
			else{
				auto cmp=[&](int x,int y){
					for(int i=0;i<g2[x].size()&&i<g2[y].size();++i){
						if(rk[g2[x][i]]!=rk[g2[y][i]]){
							return rk[g2[x][i]]<rk[g2[y][i]];
						}
					}
					return g2[x].size()<g2[y].size();
				};
				auto cmp2=[&](int x,int y){
					for(int i=0;i<g2[x].size()&&i<g2[y].size();++i){
						if(rk[g2[x][i]]!=rk[g2[y][i]]){
							return rk[g2[x][i]]>rk[g2[y][i]];
						}
					}
					return g2[x].size()>g2[y].size();
				};
				sort(g2[u].begin(),g2[u].end(),cmp2);
				auto it=lower_bound(res.begin(),res.end(),u,cmp);
				if(it==res.end()){
					rk[u]=res.size()+1;
				}
				else{
					rk[u]=rk[*it];
					if(cmp(u,*it)){
						for(auto it2=it;it2!=res.end();++it2)++rk[*it2];
					}
				}
				res.insert(it,u);
			}
		}
		for(int i=n-1;i>=0;--i){
			int j=i;
			while(j-1>=0&&rk[res[j-1]]==rk[res[i]])--j;
			for(int k=j;k<=i;++k)ans[uu][res[k]]=n-i;
			i=j;
		}
	}
	int m;cin>>m;
	vector<int>p,ps,pt;
	while(m--){
		p.clear();
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(ox||oy)find_path(s,0,t,p);
		if(!ox)ps={s};
		else ps=p;
		if(!oy)pt={t};
		else pt=p;
		int cnt=0;
		for(auto s:ps)for(auto t:pt){
			cnt+=(ans[s][t]<=r);
		}
		cout<<cnt<<'\n';
	} 
}
