#include "bits/stdc++.h"
using namespace std;
int c,n,root;
int fa[100001],bz[100001],tot[100001];
vector<int> decc[100001],g[100001];
void dfs(int x,int lst){
	fa[x]=lst;
	for(int i:g[x])
		if(i!=lst) dfs(i,x);
}
int f(int x,int y){
	if(x==root && y==root) return 1;
	if(x==root && y!=root) return 2;
	if(x!=root && y==x) return 1;
	if(x!=root && y==root) return 2;
	if(x!=root && y!=root && y!=x) return 3;
	return 0;
}
int ask(int s,int t,int ox,int oy,int r){
	for(int tmp=s;tmp;tmp=fa[tmp]) bz[tmp]=1;
	int lca=0;
	for(int tmp=t;tmp;tmp=fa[tmp])
		if(bz[tmp]){lca=tmp;break;}
	vector<int> seq,seq1,seq2;
	for(int tmp=s;tmp!=lca;tmp=fa[tmp]) seq.push_back(tmp);
	for(int tmp=t;tmp!=lca;tmp=fa[tmp]) seq.push_back(tmp);
	seq.push_back(lca);
	if(!ox) seq1.push_back(s);
	else seq1=seq;
	if(!oy) seq2.push_back(t);
	else seq2=seq;
	int ans=0;
	for(int i:seq1)
		for(int j:seq2)
			if(f(i,j)<=r) ans++;
	for(int tmp=s;tmp;tmp=fa[tmp]) bz[tmp]=0;
	return ans;
}
int ask2(int s,int t,int ox,int oy,int r){
	if(!ox && !oy) return (s==t);
	if(!ox || !oy) return 1;
	for(int tmp=s;tmp;tmp=fa[tmp]) bz[tmp]=1;
	int lca=0;
	for(int tmp=t;tmp;tmp=fa[tmp])
		if(bz[tmp]){lca=tmp;break;}
	vector<int> seq;
	for(int tmp=s;tmp!=lca;tmp=fa[tmp]) seq.push_back(tmp);
	for(int tmp=t;tmp!=lca;tmp=fa[tmp]) seq.push_back(tmp);
	seq.push_back(lca);
	for(int tmp=s;tmp;tmp=fa[tmp]) bz[tmp]=0;
	return seq.size();
}
int main(void){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v,g[u].push_back(v),g[v].push_back(u);
		tot[u]++,tot[v]++;
	}
	for(int i=1;i<=n;i++)
		if(tot[i]==n-1){root=i;break;}
	dfs(1,0);
	int m;
	cin>>m;
	for(int i=1,s,t,ox,oy,r;i<=m;i++){
		cin>>s>>t>>ox>>oy>>r;
		if(root) cout<<ask(s,t,ox,oy,r)<<'\n';
		else cout<<ask2(s,t,ox,oy,r)<<'\n';
	}
	fclose(stdin);
	fclose(stdout);
}
