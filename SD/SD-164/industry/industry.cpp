#include<bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef pair<int,int> pii;
#define debug(x) cerr<<"#"<<__LINE__<<" : "<<#x<<" = "<<(x)<<'\n';
const int _MAXn=1e5+100;
const int _MAXnp=20;

int n,m;
void Solve0(){
	int u,v,pu,pv;
	int prt;
	scanf("%d",&n);
	for(int i=1;i<n;i++){
		pu=u,pv=v;
		scanf("%d%d",&u,&v);
		if(pu==u||pu==v)prt=pu;
		if(pv==u||pv==v)prt=pv;
	}
	scanf("%d",&m);
	int s,t,v1,v2,rnk;
	for(int i=1;i<=m;i++){
		scanf("%d%d%d%d%d",&s,&t,&v1,&v2,&rnk);
		vector<int> xptr,yptr;
		if(v1){
			if(s==t)xptr.push_back(s);
			else if(s==prt)xptr.push_back(t),xptr.push_back(prt);
			else if(t==prt)xptr.push_back(s),xptr.push_back(prt);
			else xptr.push_back(s),xptr.push_back(t),xptr.push_back(prt);
		}else xptr.push_back(s);
		if(v2){
			if(s==t)yptr.push_back(s);
			else if(s==prt)yptr.push_back(t),yptr.push_back(prt);
			else if(t==prt)yptr.push_back(s),yptr.push_back(prt);
			else yptr.push_back(s),yptr.push_back(t),yptr.push_back(prt);
		}else yptr.push_back(t);
		int ans=0;
		for(auto i:xptr)for(auto j:yptr){
//			debug(i);
//			debug(j); 
			int trk=0;
			if(i==prt){
				if(j==prt)trk=1;
				else trk=2;
			}else{
				if(j==i)trk=1;
				else if(j==prt)trk=2;
				else trk=3;
			}
			ans+=trk<=rnk;
		}
		printf("%d\n",ans);
	}
}

vector<int> edge[_MAXn];
int fat[_MAXn],dep[_MAXn];
void dfs(int u,int fa){
	fat[u]=fa;
	dep[u]=dep[fa]+1;
	for(auto v:edge[u]){
		if(v==fa)continue;
		dfs(v,u);
	}
}
int dp[_MAXnp][_MAXn];
int lca(int u,int v){
	if(dep[u]>dep[v])swap(u,v);
	//dep[u]<=dep[v]
	for(int i=17;i>=0;i--){
		if(dep[dp[i][v]]>=dep[u])v=dp[i][v];
	}
	if(u==v)return u;
	for(int i=17;i>=0;i--){
		if(dp[i][u]==dp[i][v])continue;
		u=dp[i][u],v=dp[i][v];
	}
	return fat[u];
}

void Solve1(){
	int u,v;
	scanf("%d",&n);
	for(int i=1;i<n;i++){
		scanf("%d%d",&u,&v);
		edge[u].push_back(v);
		edge[v].push_back(u);
	}
	scanf("%d",&m);
	int s,t,v1,v2,rnk;
	dfs(1,0);
	for(int i=1;i<=n;i++){
		dp[0][i]=fat[i];
	}
	for(int i=1;(1<<i)<=n;i++){
		for(int j=1;j<=n;j++){
			dp[i][j]=dp[i-1][dp[i-1][j]];
		}
	}
	for(int i=1;i<=m;i++){
		int ans=0;
		scanf("%d%d%d%d%d",&s,&t,&v1,&v2,&rnk);
		if(v1==0&&v2==0)ans=(s==t);
		if(v1==0&&v2==1)ans=1;
		if(v1==1&&v2==0)ans=1;
		if(v1==1&&v2==1){
			int lc=lca(s,t);
			ans=dep[s]+dep[t]-2*dep[lc]+1;
		}
		printf("%d\n",ans);
	}
}

int caseid; 
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d",&caseid);
	if(caseid==1)Solve0();
	if(caseid==2)Solve1();
	return 0;
}

