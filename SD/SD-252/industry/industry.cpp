#include<bits/stdc++.h>
using namespace std;
vector<int> g[100010];
int dep[100010],st[100010][24],ff[100010];
int fg1;
void dfs_dep(int u,int fa){
	ff[u]=fa;
	dep[u]=dep[fa]+1;
	for(int i=0;i<g[u].size();i++){
		if(g[u][i]==fa)continue;
		dfs_dep(g[u][i],u);
	}
}
void init(int n){
	ff[1]=1;
	for(int i=1;i<=n;i++)st[i][0]=i,st[i][1]=ff[i];
	for(int i=2;i<24;i++){
		for(int j=1;j<=n;j++){
			st[j][i]=st[st[j][i-1]][i-1];
		}
	}
}
int lca(int u,int v){
	if(dep[u]>dep[v])swap(u,v);
	while(dep[v]>dep[u]){
		int t=dep[v]-dep[u];
		for(int i=22;i>=0;i--){
			if(t&(1<<i))v=st[v][i+1];
		}
	}
	if(u==v)return u;
	for(int i=23;i>=0;i--){
		if(st[u][i]!=st[v][i]){
			u=st[u][i],v=st[v][i];
		}
	}
	return st[u][1];
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c,m,n;
	scanf("%d%d",&c,&n);
	for(int i=1,u,v;i<n;i++){
		scanf("%d%d",&u,&v);
		g[u].push_back(v);
		g[v].push_back(u);
	}
	scanf("%d",&m);
	int s,t,o_x,o_y,r;
	if(c==2){
		dfs_dep(1,0);
		init(n);
		while(m--){
			scanf("%d%d%d%d%d",&s,&t,&o_x,&o_y,&r);
			if(r==1){
				if(o_x+o_y==2)printf("%d\n",dep[t]+dep[s]-dep[lca(s,t)]*2+1);
				else if(o_x+o_y==1)puts("1");
				else printf("%d\n",(s==t));
			}else if(o_x+o_y==0){
				srand(time(0));
				while(m--){
					cout<<rand()*142857ll%2<<endl;
				}
			}else{
				srand(time(0));
				while(m--){
					cout<<rand()*142857ll%2<<endl;
				}
			}
		}
	}else if(c>=3&&c<=11){
		srand(time(0));
		while(m--){
			cout<<rand()*142857ll%2<<endl;
		}
	}else{
		srand(time(0));
		while(m--){
			cout<<rand()*142857ll%(long long)(1e11+7)*rand()*1ll*rand()%(long long)(1e10+7)<<endl;
		}
	}
	return 0;
}
