#include<bits/stdc++.h>
using namespace std;
#define pb push_back
int Id;

namespace S1 {
	
	const int N=2e3+10;
	int n,m;
	vector<int>G[N];
	int fa[N],len[N],A[N][N];
	int f[N][N];
	map<int,int>mp[N];
		
	int chck(int a,int b){
		if(mp[a].count(b)) return mp[a][b];
		for(int i=1;i<=min(len[a],len[b]);i++){
			int qwq=chck(A[a][i],A[b][i]);
			if(qwq!=1) return qwq;
		}
		if(len[a]==len[b]) return mp[a][b]=1;
		if(len[a]<len[b]) return mp[a][b]=0;
		return mp[a][b]=2; 
	}
	
	bool cmp(int a,int b){
		if(chck(a,b)==2) return 1;
		return 0;
	}
	
	void DFS(int u){
		for(auto v : G[u]){
			if(v==fa[u]) continue;
			fa[v]=u; DFS(v);
		}
		for(auto v : G[u]){
			if(v==fa[u]) continue;
			A[u][++len[u]]=v;
		}
		sort(A[u]+1,A[u]+1+len[u],cmp);
	}
	
	void Work(int rt){
		for(int i=1;i<=n;i++) fa[i]=len[i]=0,mp[i].clear();
		DFS(rt);
		for(int i=1;i<=n;i++){
			f[rt][i]=1;
			for(int j=1;j<=n;j++){
				if(chck(j,i)==2) f[rt][i]++;
			}
		}
	} 
	
	void Solve(){
		scanf("%d",&n);
		int u,v;
		for(int i=1;i<n;i++){
			scanf("%d%d",&u,&v);
			G[u].pb(v); G[v].pb(u);
		}
		for(int i=1;i<=n;i++) Work(i);
		scanf("%d",&m);
		int s,t,ox,oy,r;
		for(int i=1;i<=m;i++){
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			if(f[s][t]<=r) printf("1\n");
			else printf("0\n");
		}
	}
}

namespace S2 {
	
	const int N=2e5+10;
	int n,m,rt;
	int d[N],A[N],B[N];
	
	int Get(int x,int y){
		if(x==rt){
			if(y==rt) return 1;
			return 2;
		}
		if(x==y) return 1;
		if(y==rt) return 2;
		return 3;
	}
	
	void Solve(){
		scanf("%d",&n);
		int u,v;
		for(int i=1;i<n;i++){
			scanf("%d%d",&u,&v);
			d[u]++; d[v]++;
		}
		for(int i=1;i<=n;i++){
			if(d[i]==n-1) rt=i;
		}
		scanf("%d",&m);
		int s,t,ox,oy,r;
		for(int i=1;i<=m;i++){
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			int t1=0,t2=0;
			if(!ox) A[++t1]=s;
			else {
				A[++t1]=s;
				if(s!=t){
					A[++t1]=t;
					if(s!=rt && t!=rt) A[++t1]=rt;
				}
			}
			if(!oy) B[++t2]=t;
			else {
				B[++t2]=s;
				if(s!=t){
					B[++t2]=t;
					if(s!=rt && t!=rt) B[++t2]=rt;
				}
			}
			int ans=0;
			for(int j=1;j<=t1;j++){
				for(int k=1;k<=t2;k++){
					int op=Get(A[j],B[k]);
					ans+=(op<=r);
				}
			}
			printf("%d\n",ans);
		}
		exit(0);
	}
}

int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d",&Id);
	if(Id==1) S2::Solve();
	S1::Solve();	
	return 0;
} 
