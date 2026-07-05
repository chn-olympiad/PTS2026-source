#include<bits/stdc++.h>
int n,m,C;
const int maxn=2e3+3,maxp=1e5+5;
std::vector<int> G[maxp];
int fa[maxn][maxn],rk[maxn][maxn],have[maxn][maxn],d[maxn][maxn],nrk[maxn][maxn];
std::queue<int> q;
std::vector<int> need;
int cnt;
void dfs(int rt,int u){
	if(rt!=u and G[u].size()==1){
		q.push(u);
		rk[rt][u]=1;
		return;
	}
	for(int v:G[u]){
		if(v==fa[rt][u]) continue;
		d[rt][u]++;
		fa[rt][v]=u;
		dfs(rt,v);
	}
}
void upd(int rt,int u){
	if(u==rt) return;
	have[fa[rt][u]][rk[rt][u]]++;
	d[rt][fa[rt][u]]--;
	if(d[rt][fa[rt][u]]==0){
		need.push_back(fa[rt][u]);
	}
}
int root;
bool cmp(int x,int y){
	for(int i=cnt;i>=1;i--){
		if(have[x][i]<have[y][i]) return 1;
		if(have[x][i]>have[y][i]) return 0;
	}
	return 0;
}
bool cmp2(int x,int y){
	return rk[root][x]>rk[root][y];
}
int p[maxp];
int lb[maxp],dep[maxp],f[maxp];
void dfs2(int u){
	int pp=f[u],qq=lb[pp],rr=lb[qq];
	lb[u]=dep[pp]-dep[qq]==dep[qq]-dep[rr]?rr:pp;
	dep[u]=dep[pp]+1;
	for(int v:G[u]){
		if(v==f[u]) continue;
		f[v]=u;
		dfs2(v);
	}
}
int dist(int u,int v){
	int uu=u,vv=v;
	if(dep[u]<dep[v]) std::swap(u,v);
	while(dep[u]>dep[v]){
		if(dep[lb[u]]>=dep[v]) u=lb[u];
		else u=f[u];
	}
	while(u!=v){
		if(lb[u]!=lb[v]) {
			u=lb[u];
			v=lb[v];
		}
		else{
			u=f[u];
			v=f[v];
		}
	}
	return dep[uu]+dep[vv]-2*dep[u]+1;
}
int dd[maxp];
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	//std::cout<<"??\n";
	std::cin>>C>>n;
	//std::cout<<"??\n";
	for(int i=1;i<n;i++){
		int u,v; std::cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
		dd[u]++; dd[v]++;
	}
	//std::cout<<"?\n";
	//std::cout<<C<<"\n";
	if(C==1){
		int sp=0;
		for(int i=1;i<=n;i++){
			if(dd[i]==n-1) sp=i;
		}
		std::cin>>m;
		while(m--){
			int s,t,ox,oy,r;std::cin>>s>>t>>ox>>oy>>r;
			if(s==t){
				std::cout<<"1\n";
				continue;
			}
			if(s!=sp and t!=sp){
			//	std::cout<<s<<" "<<t<<" ";
				if(ox==0 and oy==0){
					std::cout<<(r>=3)<<"\n";
				}
				else if(ox==0 or oy==0){
					std::cout<<std::min(r,3)<<"\n";
				}
				else{
					if(r==1) std::cout<<"3\n";
					else if(r==2) std::cout<<"7\n";
					else std::cout<<"9\n";
				}
			}
			else {
				if(ox==0 and oy==0){
					std::cout<<(r>=2)<<"\n";
				}
				else if(ox==0 or oy==0){
					std::cout<<std::min(r,2)<<"\n";
				}
				else{
					if(r==1) std::cout<<"2\n";
					else std::cout<<"4\n";
				}
			}
		}
		return 0;
	}
	if(C==2){
	//	std::cout<<"in\n";
		std::cin>>m;
	//	std::cout<<m;
	//	std::cout<<"??\n";
//		return 0;
		dfs2(1);
		while(m--){
			int s,t,ox,oy,r; std::cin>>s>>t>>ox>>oy>>r;
			if(ox==1 and oy==1){
				std::cout<<dist(s,t)<<"\n";
			}
			else if(ox==1 or oy==1){
				std::cout<<"1\n";
			}
			else{
				std::cout<<(s==t)<<"\n";
			}
		}
		return 0;
	}
	std::cin>>m;
	int root1=0;
	for(int i=1;i<=n;i++){
		if(G[i].size()==n-1) root1=i;
	}
	for(int i=1;i<=n;i++){
		root=i;
		
		fa[i][i]=0;dfs(i,i);
		cnt=1;
		while(!q.empty()){
			int val=rk[i][q.front()];
			while(!q.empty() and val==rk[i][q.front()]){
				upd(i,q.front()); q.pop();
			}
			if(need.empty()) continue;
			std::sort(need.begin(),need.end(),cmp);
			int lst=0;
			for(int u:need){
				if(lst==0 or cmp(lst,u)){
					cnt++;
				}
				rk[i][u]=cnt;
				lst=u;
				q.push(u);
			}
			need.clear();
		}
		for(int u=1;u<=n;u++){
			p[u]=u;
		}
		std::sort(p+1,p+1+n,cmp2);
		int tot=0;
		for(int j=1;j<=n;j++){
			int u=p[j];
			if(rk[i][u]!=rk[i][p[j-1]]){
				nrk[i][u]=j;
			}
			else nrk[i][u]=nrk[i][p[j-1]];
		//	std::cout<<i<<" "<<u<<" "<<nrk[i][u]<<"\n";
		}
		for(int u=1;u<=n;u++){
		//	std::cout<<"? "<<i<<" "<<u<<" "<<rk[i][u]<<"\n";
		}
		for(int u=1;u<=n;u++){
			if(u==i) continue;
			have[fa[i][u]][rk[i][u]]--;
		}
	}
	for(int i=1;i<=m;i++){
		int s,t,ox,oy,r; std::cin>>s>>t>>ox>>oy>>r;
		if(nrk[s][t]<=r) std::cout<<"1\n";
		else std::cout<<"0\n";
	}
}
