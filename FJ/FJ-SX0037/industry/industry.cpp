#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll N=2e5+5;
ll c,n,m,dfn[N],cnt,top[N],dep[N],siz[N],hson[N],fa[N];
vector<ll> G[N];
void input(){
	cin >>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin >>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
}
void dfs(int u){
	siz[u]=1;
	hson[u]=0;
	dep[u]=dep[fa[u]]+1;
	for(auto v:G[u]){
		if(v==fa[u])continue;
		fa[v]=u;
		dfs(v);
		siz[u]+=siz[v];
		if(siz[v]>siz[hson[u]])hson[u]=v;
	}
}
void dfs2(int u,int t){
	dfn[u]=++cnt;
	top[u]=t;
	if(!hson[u])return;
	dfs2(hson[u],t);
	for(auto v:G[u]){
		if(v!=fa[u]&&v!=hson[u])dfs2(v,v);
	}
}
int lca(int u,int v){
	while(top[u]!=top[v]){
		if(dep[top[u]]<dep[top[v]])swap(u,v);
		u=fa[top[u]];
	}
	if(dep[u]>dep[v])swap(u,v);
	return u;
}
int dis(int u,int v){
	return dep[u]+dep[v]-2*dep[lca(u,v)];
}
void solve1(){
	input();
	int root=0;
	for(int i=1;i<=n;i++){
		if((ll)G[i].size()==n-1)root=i;
	}
	cin >>m;
	while(m--){
		int s,t,op1,op2,r,cnt=0;
		cin >>s>>t>>op1>>op2>>r;
		if(s==t){
			cout <<1<<"\n";
			continue;
		}
		if(op1){
			if(s!=root&&t!=root){
				if(!op2){
					cnt+=1+(2<=r)+(3<=r);
				}else{
					cnt+=(1+(2<=r)+(3<=r))*2+1+(2<=r)+(2<=r);
				}
			}else{
				if(!op2)cnt+=1+(2<=r);
				else cnt+=(1+(2<=r))*2;
			}
		}else{
			if(s!=root&&t!=root){
				if(!op2)cnt+=(3<=r);
				else cnt+=1+(2<=r)+(3<=r);
			}else{
				if(!op2)cnt+=(2<=r);
				else cnt+=1+(2<=r);
			}
		}
		cout <<cnt<<"\n";
	}
}
void solve2(){
	input();
	dfs(1);
	dfs2(1,1);
	cin >>m;
	while(m--){
		int s,t,op1,op2,r;
		cin >>s>>t>>op1>>op2>>r;
		if(!op1&&!op2)cout <<(s==t)<<"\n";
		else if(op1!=op2)cout <<1<<"\n";
		else cout <<dis(s,t)+1<<"\n";
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin >>c;
	if(c==1)solve1();
	if(c==2)solve2();
}
