#include<bits/stdc++.h>
using namespace std;
int sparkle,n,pk[11][11][11],deep[11];
vector<int>e[11],son[11],v[11];
void dfs(int pos,int fa,int rt){
	deep[pos]=deep[fa]+1;
	for(int v:e[pos]){
		if(v==fa) continue;
		dfs(v,pos,rt);
	}
	son[pos].resize(0);
	for(int v:e[pos]){
		if(v==fa) continue;
		son[pos].push_back(v);
	}
	sort(son[pos].begin(),son[pos].end(),[&](int x,int y){return pk[rt][x][y]>0;});
	for(int i:v[rt]){
		for(int j=0;j<min(son[pos].size(),son[i].size());j++){
			if(pk[rt][son[pos][j]][son[i][j]]){
				pk[rt][pos][i]=pk[rt][son[pos][j]][son[i][j]];
//				cout<<pos<<' '<<i<<' '<<son[pos][j]<<' '<<son[i][j]<<' '<<pk[rt][pos][i]<<'\n';
				break;
			}
		}
		if(pk[rt][pos][i]<-1){
			if(son[pos].size()>son[i].size()) pk[rt][pos][i]=1;
			else if(son[pos].size()<son[i].size()) pk[rt][pos][i]=-1;
			else pk[rt][pos][i]=0;
		}
		pk[rt][i][pos]=-pk[rt][pos][i];
	}
	v[rt].push_back(pos);
}
void subtask5_8(){
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		e[u].push_back(v),e[v].push_back(u);
	}
	memset(pk,128,sizeof(pk));
	for(int i=1;i<=n;i++) dfs(i,0,i);
//	for(int i=1;i<n;i++) for(int j=i+1;j<=n;j++) cout<<i<<' '<<j<<' '<<pk[3][i][j]<<'\n';
	int q;
	cin>>q;
	while(q--){
		int x,y,m1,m2,k;
		cin>>x>>y>>m1>>m2>>k;
		int rank=1;
		for(int i=1;i<=n;i++) if(pk[x][i][y]==1) rank++;
		cout<<(rank<=k)<<'\n';
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>sparkle>>n;
//	if(sparkle>1&&sparkle<5) 
	subtask5_8();
	return 0;
}
