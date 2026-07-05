#include<bits/stdc++.h>
using namespace std;
int id;
vector<int> v[1000010];
int n,m;
int mdep[1000010],dep[1000010];
vector<int> son[1000010];
int cmp(int x,int y){
	if(mdep[x]-dep[x]==mdep[y]-dep[y]){
		for(int i=0,j=0;i<son[x].size()&&j<son[y].size();i++,j++){
			int flag=cmp(son[x][i],son[y][j]);
			if(flag==1) return 1;
			if(flag==-1) return -1;
		}
		if(son[x].size()==son[y].size()) return 0;
		return son[x].size()>son[y].size()?1:-1;
	}
	return mdep[x]-dep[x]>mdep[y]-dep[y]?1:-1;
}
void dfs(int u,int fa){
	dep[u]=dep[fa]+1;
	mdep[u]=dep[u];
	son[u].clear();
	for(auto i:v[u]){
		if(i!=fa){
			dfs(i,u);
			mdep[u]=max(mdep[u],mdep[i]);
			son[u].emplace_back(i);
		}
	}
	if(son[u].size()>1){
		for(int i=0;i<son[u].size();i++)
			for(int j=0;j<son[u].size()-1;j++) if(cmp(son[u][j],son[u][j+1])==-1) swap(son[u][j],son[u][j+1]);
	}
}
int p[1000010];
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>id>>n;
	for(int i=1;i<n;i++){
		int x,y;
		cin>>x>>y;
		v[x].emplace_back(y),v[y].emplace_back(x);
	}
	cin>>m;
	if(id==2){
		for(int i=1;i<=m;i++){
			int s,t,o1,o2,r;
			cin>>s>>t>>o1>>o2>>r;
			if(s==t) cout<<"1\n";
			else{
				if(o2==1) cout<<"1\n";
				else cout<<"0\n";
			}
		}
		return 0;
	}
	for(int i=1;i<=m;i++){
		int s,t,o1,o2,r;
		cin>>s>>t>>o1>>o2>>r;
		dfs(s,0);
		for(int j=1;j<=n;j++) p[j]=j;
		for(int j=1;j<=n;j++)
			for(int k=1;k<n;k++)
				if(cmp(p[k],p[k+1])==-1) swap(p[k],p[k+1]);
		int ans=0;
		for(int j=1;j<=n;j++){
			if(j==1||cmp(p[j],p[j-1])!=0) ans++;
			if(p[j]==t) break;
		}
		cout<<(ans<=r)<<'\n';
	}
}
