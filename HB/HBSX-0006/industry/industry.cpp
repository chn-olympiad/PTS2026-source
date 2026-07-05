#include<bits/stdc++.h>
using namespace std;
namespace BF {
	const int N=2005;
	vector<int>vec[N],e[N],ans[N];
	int n,q,fa[N],maxd[N],cnt[N],val[N],rk[N][N];
	inline void dfs(int u,int f) {
		maxd[u]=1;fa[u]=f;
		for(int v:e[u]) {
			if(v==f)continue;dfs(v,u);
			maxd[u]=max(maxd[u],maxd[v]+1);
		}
		vec[maxd[u]].push_back(u);return;
	}
	inline bool cmp(int x,int y) {
		for(int i=0;i<min(ans[x].size(),ans[y].size());i++)
			if(ans[x][i]!=ans[y][i])return ans[x][i]>ans[y][i];
		return ans[x].size()>ans[y].size();
	}
	inline void solve() {
		scanf("%d",&n);
		for(int i=1,u,v;i<n;i++) {
			scanf("%d %d",&u,&v);
			e[u].push_back(v);e[v].push_back(u);
		}
		for(int rt=1;rt<=n;rt++) {
			for(int i=0;i<=n;i++)ans[i].clear();dfs(rt,0);int m=0;
			for(int i=1;i<=n;i++) {
				if(vec[i].empty())break;
				for(int u:vec[i])
					sort(ans[u].begin(),ans[u].end(),greater<int>());
				sort(vec[i].begin(),vec[i].end(),cmp);
				reverse(vec[i].begin(),vec[i].end());int las=0;
				for(int u:vec[i]) {
					if(!las||cmp(u,las)){m++;las=u;}
					val[u]=m;cnt[m]++;ans[fa[u]].push_back(m);
				}
				vec[i].clear();
			}
			for(int i=m;i>=1;i--)cnt[i]+=cnt[i+1];
			for(int i=1;i<=n;i++)rk[rt][i]=cnt[val[i]+1]+1;
			for(int i=1;i<=m;i++)cnt[i]=0;
		}
		scanf("%d",&q);
		for(int s,t,opx,opy,R;q--;) {
			scanf("%d %d %d %d %d",&s,&t,&opx,&opy,&R);
			if(!opx&&!opy){printf("%d\n",rk[s][t]<=R);continue;}
		}
		return;
	}
}
namespace solve_R1 {
	const int N=1e5+5,lgN=18;
	vector<int>e[N];int n,q,dep[N],fa[N][lgN];
	inline void dfs(int u,int f) {
		dep[u]=dep[f]+1;fa[u][0]=f;
		for(int i=1;i<lgN;i++)fa[u][i]=fa[fa[u][i-1]][i-1];
		for(int v:e[u])if(v!=f)dfs(v,u);return;
	}
	inline int lca(int u,int v) {
		if(dep[u]<dep[v])swap(u,v);
		for(int i=lgN-1;i>=0;i--)
			if(dep[fa[u][i]]>=dep[v])u=fa[u][i];
		if(u==v)return u;
		for(int i=lgN-1;i>=0;i--)
			if(fa[u][i]!=fa[v][i]) {
				u=fa[u][i];v=fa[v][i];
			}
		return fa[u][0];
	}
	inline void solve() {
		scanf("%d",&n);
		for(int i=1,u,v;i<n;i++) {
			scanf("%d %d",&u,&v);
			e[u].push_back(v);e[v].push_back(u);
		}
		dfs(1,0);scanf("%d",&q);
		for(int s,t,opx,opy,R;q--;) {
			scanf("%d %d %d %d %d",&s,&t,&opx,&opy,&R);
			if(R==1) {
				if(opx==0&&opy==0) {
					printf("%d\n",(s==t));continue;
				}
				if(opx==1&&opy==1) {
					printf("%d\n",dep[s]+dep[t]-dep[lca(s,t)]*2+1);continue;
				}
				puts("1");continue;
			}
			puts("0");
		}
		return;
	}
}
namespace solveA {
	const int N=1e5+5;int deg[N],rt,n,q;
	inline int query(int x,int y) {
		if(x==y)return 1;if(x==rt||y==rt)return 2;return 3;
	}
	inline void solve() {
		scanf("%d",&n);rt=0;
		for(int i=1,u,v;i<n;i++) {
			scanf("%d %d",&u,&v);
			deg[u]++;deg[v]++;
		}
		for(int i=1;i<=n;i++)
			if(deg[i]==n-1){rt=i;break;}
		scanf("%d",&q);
		for(int s,t,opx,opy,R;q--;) {
			scanf("%d %d %d %d %d",&s,&t,&opx,&opy,&R);vector<int>vecs,vect;
			if(opx==0)vecs.push_back(s);
			else {
				if(s==t)vecs.push_back(s);
				else if(s==rt||t==rt) {
					vecs.push_back(rt);vecs.push_back(s^t^rt);
				}
				else{vecs.push_back(s);vecs.push_back(t);vecs.push_back(rt);}
			}
			if(opy==0)vect.push_back(t);
			else {
				if(s==t)vect.push_back(s);
				else if(s==rt||t==rt) {
					vect.push_back(rt);vect.push_back(s^t^rt);
				}
				else{vect.push_back(s);vect.push_back(t);vect.push_back(rt);}
			}
			int ans=0;
			for(int S:vecs)
				for(int T:vect)
					ans+=(query(S,T)<=R);
			printf("%d\n",ans);
		}
		return;
	}
}
namespace solve_R2 {
	const int N=1e5+5;bool book[N];
	int n,q,rt=-1,fa[N],maxd[N],maxdep[N],maxi[N],secmaxi[N],val[N],cnt[N],rk[N],son[N];
	vector<int>e[N],ans[N],vec[N];
	inline void dfs1(int u,int fa) {
		maxdep[u]=1;maxi[u]=-1;secmaxi[u]=-1;
		for(int v:e[u]) {
			if(v==fa)continue;dfs1(v,u);int t=maxdep[v]+1;
			if(t>maxdep[u]) {
				maxi[u]=v;secmaxi[u]=maxdep[u];maxdep[u]=t;
			}
			else if(t>secmaxi[u])secmaxi[u]=t;
		}
		return;
	}
	inline void dfs2(int u,int fa) {
		if(fa) {
			int t=maxdep[fa]+1;
			if(maxi[fa]==u)t=secmaxi[fa]+1;
			if(t>maxdep[u]) {
				maxi[u]=fa;secmaxi[u]=maxdep[u];maxdep[u]=t;
			}
			else if(t>secmaxi[u])secmaxi[u]=t;
		}
		for(int v:e[u]) {
			if(v==fa)continue;dfs2(v,u);
		}
		if(maxdep[u]==secmaxi[u]) {
			assert(rt==-1);rt=u;
		}
		else son[u]=maxi[u];return;
	}
	inline void dfs(int u,int f) {
		maxd[u]=1;fa[u]=f;
		for(int v:e[u]) {
			if(v==f)continue;dfs(v,u);
			maxd[u]=max(maxd[u],maxd[v]+1);
		}
		vec[maxd[u]].push_back(u);return;
	}
	inline bool cmp(int x,int y) {
		for(int i=0;i<min(ans[x].size(),ans[y].size());i++)
			if(ans[x][i]!=ans[y][i])return ans[x][i]>ans[y][i];
		return ans[x].size()>ans[y].size();
	}
	inline void solve() {
		scanf("%d",&n);
		for(int i=1,u,v;i<n;i++) {
			scanf("%d %d",&u,&v);
			e[u].push_back(v);e[v].push_back(u);
		}
		dfs1(1,0);dfs2(1,0);
		if(rt!=-1) {
			for(int i=0;i<=n;i++)ans[i].clear();dfs(rt,0);int m=0;
			for(int i=1;i<=n;i++) {
				if(vec[i].empty())break;
				for(int u:vec[i])
					sort(ans[u].begin(),ans[u].end(),greater<int>());
				sort(vec[i].begin(),vec[i].end(),cmp);
				reverse(vec[i].begin(),vec[i].end());int las=0;
				for(int u:vec[i]) {
					if(!las||cmp(u,las)){m++;las=u;}
					val[u]=m;cnt[m]++;ans[fa[u]].push_back(m);
				}
				vec[i].clear();
			}
			son[rt]=0;
			for(int u:e[rt])
				if(val[u]>val[son[rt]])son[rt]=u;
		}
		scanf("%d",&q);
		for(int s,t,opx,opy,R;q--;) {
			scanf("%d %d %d %d %d",&s,&t,&opx,&opy,&R);
			if(opx==0&&opy==0&&R==2) {
				if(s!=rt)	printf("%d\n",son[s]==t);
				else		printf("%d\n",val[t]==val[son[s]]);
			}
		}
		return;
	}
}
int main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int id;scanf("%d",&id);
	if(id==1) {
		solveA::solve();return 0;
	}
	if(id==2) {
		solve_R1::solve();return 0;
	}
	if(id==3||id==4) {
		solve_R2::solve();return 0;
	}
	BF::solve();return 0;
}
