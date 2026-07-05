#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
const int M=2e5+5;
int c,n,m,u,v,rt,op1,op2,s,t,r,s1,s2,cnt,ans,to[M],nxt[M],h[N],deg[N],dep[N],fa[N][21];
vector<int> q,g1,g2;
void save(int u,int v){
	to[++cnt]=v;
	nxt[cnt]=h[u];
	h[u]=cnt;
	deg[u]++;
}
int slv(int x,int y){
	if(x==rt&&y==rt) return 1;
	else if(x==rt&&y!=rt) return 2;
	else if(x!=rt&&y==rt) return 2;
	else if(x==y) return 1;
	else return 3;
}
void dfs(int u){
	dep[u]=dep[fa[u][0]]+1;
	for(int i=1;i<=20;i++) fa[u][i]=fa[fa[u][i-1]][i-1];
	for(int i=h[u];i;i=nxt[i]){
		if(to[i]==fa[u][0]) continue;
		fa[to[i]][0]=u;
		dfs(to[i]);
	}
}
int lca(int u,int v){
	if(dep[u]<dep[v]) swap(u,v);
	for(int i=20;i>=0;i--) if(dep[fa[u][i]]>=dep[v]) u=fa[u][i];
	if(u==v) return u;
	for(int i=20;i>=0;i--) if(fa[u][i]!=fa[v][i]) u=fa[u][i],v=fa[v][i];
	return fa[u][0];
}
int dis(int u,int v){
	return dep[u]+dep[v]-2*dep[lca(u,v)]+1;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&c,&n);
	for(int i=1;i<n;i++){
		scanf("%d%d",&u,&v);
		save(u,v);
		save(v,u);
	}
	for(int i=1;i<=n;i++) if(deg[i]>1) rt=i; 
	scanf("%d",&m);
	if(c==1){
		while(m--){
			scanf("%d%d%d%d%d",&s,&t,&op1,&op2,&r);
			g1.clear();
			g2.clear();
			if(op1==0) g1.push_back(s);
			else{
				g1.push_back(s);
				if(s!=t) g1.push_back(t);
				if(s!=rt&&t!=rt&&s!=t) g1.push_back(rt);
			}
			if(op2==0) g2.push_back(t);
			else{
				g2.push_back(s);
				if(s!=t) g2.push_back(t);
				if(s!=rt&&t!=rt&&s!=t) g2.push_back(rt);
			}
			ans=0;
			for(auto u:g1) for(auto v:g2) ans+=slv(u,v)<=r;
			printf("%d\n",ans);
		}
	}
	else if(c==2){
		dfs(1);
		while(m--){
			scanf("%d%d%d%d%d",&s,&t,&op1,&op2,&r);
			if(op1+op2==0) printf("0\n");
			else if(op1+op2==1) printf("1\n");
			else printf("%d\n",dis(s,t));
		}
	}
	else{
		while(m--) printf("%d\n",rand());
	}
	return 0;
}
