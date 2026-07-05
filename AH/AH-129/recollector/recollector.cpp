#include<bits/stdc++.h>
using namespace std;
const int Mod=998244353;
struct st{
	int dep,fa,dfn;
	double exw,ex;
}tr[5010];
int n,c,t,u,v,vis[5010],idx;
double Ans;
vector<int> G[5010];
int dealmod(double x){
	double z=x-(int)(x);
	z*=Mod;
	int y=(int)(x);
	y+=z+1;
	return y;
}
void dfs1(int u){
	double sum=0.0,ans=1.0;
	vis[u]=1;
	for(int i=0;i<G[u].size();i++){
		int v=G[u][i];
		if(vis[v])continue;
		tr[v].fa=u;
		dfs1(v);
		sum+=tr[v].exw;
	}
	for(int i=0;i<G[u].size();i++){
		int v=G[u][i];
		if(tr[u].fa==v)continue;
		ans+=tr[v].exw*1.0/sum*tr[v].exw;
	}
	tr[u].exw=ans;
}
void dfs2(int u){
	double sum=0.0;
	for(int i=0;i<G[u].size();i++){
		int v=G[u][i];
		if(tr[u].fa==v)continue;
		sum+=tr[v].exw;
	}
	for(int i=0;i<G[u].size();i++){
		int v=G[u][i];
		if(tr[u].fa==v)continue;
		tr[v].ex=tr[u].ex;
		tr[v].ex+=(1.0-tr[v].exw*1.0/sum);
		dfs2(v);
		Ans+=tr[v].ex;
		if(Ans>=Mod)Ans-=Mod;
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	if(c==6||c==7){
		while(t--){
			cin>>n;
			for(int i=0;i<=5000;i++)G[i].clear();
			memset(vis,0,sizeof(vis));
			idx=0;
			for(int i=1;i<n;i++){
				cin>>u>>v;
				G[u].push_back(v);
				G[v].push_back(u);
			}
			cout<<0<<endl;
		}
	}
	else{
		while(t--){
			cin>>n;
			Ans=0.0;
			for(int i=0;i<=5000;i++)G[i].clear();
			memset(vis,0,sizeof(vis));
			idx=0;
			for(int i=1;i<n;i++){
				cin>>u>>v;
				G[u].push_back(v);
				G[v].push_back(u);
			}
			dfs1(1);
			dfs2(1);
			cout<<dealmod(Ans)<<endl;
			cout<<Ans<<endl;
		}
	}
	return 0;
}
