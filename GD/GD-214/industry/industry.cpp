#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int c,n,q;
vector<int>g[N];
namespace sub1{
	int rt;
	void main(){
		for(int i=1;i<=n;i++)if(g[i].size()==n-1){
			rt=i;break;
		}
		while(q--){
			int s,t,O,o,r;cin>>s>>t>>O>>o>>r;
			if(!O&&!o){
				if(s==rt){
					if(t==rt)cout<<(r>=1)<<'\n';
					else cout<<(r>=2)<<'\n';
				}else{
					if(t==s)cout<<(r>=1)<<'\n';
					else if(t==rt)cout<<(r>=2)<<'\n';
					else cout<<(r>=3)<<'\n';
				}
			}
			if(O&&!o){
				if(t==rt){
					if(s==rt)cout<<(r>=1)<<'\n';
					else cout<<(r>=1)+(r>=2)<<'\n';
				}else{
					if(s==t)cout<<(r>=1)<<'\n'<<'\n';
					else cout<<(r>=1)+(r>=2)+(r>=3)<<'\n';
				}
			}
			if(!O&&o){
				if(s==rt){
					if(t==rt)cout<<(r>=1)<<'\n';
					else cout<<(r>=1)+(r>=2)<<'\n';
				}else{
					if(t==s)cout<<(r>=1)<<'\n';
					else if(t==rt)cout<<(r>=2)<<'\n';
					else cout<<(r>=1)+(r>=2)+(r>=3)<<'\n';
				}
			}
			if(O&&o){
				if(s==t)cout<<(r>=1)<<'\n';
				else if(s==rt||t==rt)cout<<(r>=1)+(r>=1)+(r>=2)+(r>=2)<<'\n';
				else cout<<(r>=1)*3+(r>=2)*4+(r>=3)*2<<'\n';
			}
		}
	}
}
namespace sub2{
	int dep[N],dfn[N],clk,st[N<<1][22];
	void dfs(int u,int fa){
		dep[u]=dep[fa]+1,dfn[u]=++clk,st[clk][0]=u;
		for(int v:g[u]){
			if(v==fa)continue;
			dfs(v,u);
			st[++clk][0]=u;
		}
	}
	int lca(int u,int v){
		if(dfn[u]>dfn[v])swap(u,v);
		int w=__lg(dfn[v]-dfn[u]+1);
		if(dep[st[dfn[u]][w]]<dep[st[dfn[v]-(1<<w)+1][w]])return st[dfn[u]][w];
		else return st[dfn[v]-(1<<w)+1][w];
	}
	int dist(int u,int v){return dep[u]+dep[v]-2*dep[lca(u,v)]+1;}
	void main(){
		dfs(1,0);
		for(int i=1;i<=20;i++){
			for(int j=1;j<=clk-(1<<i)+1;j++){
				if(dep[st[j][i-1]]<dep[st[j+(1<<(i-1))][i-1]])st[j][i]=st[j][i-1];
				else st[j][i]=st[j+(1<<(i-1))][i-1];
			}
		}
		while(q--){
			int s,t,O,o,r;cin>>s>>t>>O>>o>>r;
			if(!O&&!o)cout<<(s==t)<<'\n';
			else if(!O||!o)cout<<1<<'\n';
			else cout<<dist(s,t)<<'\n';
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>c>>n;
	for(int i=1;i<n;i++){
		int u,v;cin>>u>>v;
		g[u].push_back(v),g[v].push_back(u);
	}
	cin>>q;
	if(c==1)sub1::main();
	if(c==2)sub2::main();
} 
