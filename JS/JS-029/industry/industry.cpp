#include<bits/stdc++.h>
#define N 2005
using namespace std;
int ok[N][N],t[N],n,m,c;
vector<int>v[N];
vector<int>g[N];
int ccmp(int x,int y){
	if(ok[x][y]!=-2)return ok[x][y];
	for(int i=0;i<min(g[x].size(),g[y].size());i++){
		int o=ccmp(g[x][i],g[y][i]);
		if(o!=0)return ok[x][y]=o;
	}if(g[x].size()!=g[y].size())return ok[x][y]=g[x].size()<g[y].size()?-1:1;
	return ok[x][y]=0;
}bool cmp2(int x,int y){
	return ccmp(x,y)>0;
}
void dfs2(int x,int y,int z){
	if(x!=z)g[z].push_back(x);
	for(int i=0;i<v[x].size();i++)if(v[x][i]!=y)dfs2(v[x][i],x,z);
}void dfs(int x,int y){
	g[x].clear();
	dfs2(x,y,x);
	for(auto vv:v[x])if(vv!=y)dfs(vv,x);
	sort(g[x].begin(),g[x].end(),cmp2);
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1,a,b;i<n;i++)scanf("%d%d",&a,&b),v[a].push_back(b),v[b].push_back(a);
	cin>>m;
	for(int i=1;i<=m;i++){//cout<<i<<endl;
		int a,b,c,d,e;for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)ok[i][j]=-2;
		scanf("%d%d%d%d%d",&a,&b,&c,&d,&e);
		dfs(a,0);int cnt=1;
		for(int j=1;j<=n;j++)if(cmp2(j,b))cnt++;//cout<<cnt<<endl<<endl;
		if(cnt>e)printf("0\n");
		else printf("1\n");
	}return 0;
}