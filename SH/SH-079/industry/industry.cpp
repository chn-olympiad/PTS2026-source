#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int C,n,m,id,ans[N],dep[N],fa[N][20];
vector<int> vec[N];
struct node{
	int s,t,ox,oy,r,id;
}q[N];
bool cmp(node a,node b){
	return a.s<b.s;
}
void solve1(int s,int t,int ox,int oy,int r){
	int ans=-1;
	if(ox==0&&oy==0){
		if(s==id)ans=(t==id||r>=2);
		else if(t==s)ans=1;
		else if(t==id)ans=(r>=2);
		else ans=(r>=3);
	}
	else if(ox==1&&oy==1){
		if(s==t)ans=1;
		else if(s==id||t==id)ans=2+2*(r>=2);
		else ans=3+4*(r>=2)+2*(r>=3);
	}
	else{
		if(s==t)ans=1;
		else if(s==id||t==id)ans=1+(r>=2);
		else ans=1+(r>=2)+(r>=3);
	}
	cout<<ans<<'\n';
}
void dfs(int u,int f,int d){
	fa[u][0]=f;dep[u]=d;
	for(int v:vec[u]){
		if(v==f)continue;
		dfs(v,u,d+1);
	}
}
int LCA(int x,int y){
	if(dep[x]<dep[y])swap(x,y);
	for(int i=17;i>=0;i--){
		if(dep[fa[x][i]]>=dep[y])x=fa[x][i];
	}
	if(x==y)return x;
	for(int i=17;i>=0;i--){
		if(fa[x][i]!=fa[y][i]){
			x=fa[x][i];
			y=fa[y][i];
		}
	}
	return fa[x][0];
}
int dis(int x,int y){
	int z=LCA(x,y);
	return dep[x]+dep[y]-2*dep[z];
}
void solve2(int s,int t,int ox,int oy,int r){
	int ans=-1;
	if(ox==0&&oy==0)ans=(s==t);
	else if(ox==1&&oy==1)ans=dis(s,t)+1;
	else ans=1;
	cout<<ans<<'\n';
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>C>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		vec[u].push_back(v);
		vec[v].push_back(u);
	}
	cin>>m;
	if(C==1){
		for(int i=1;i<=n;i++){
			if(vec[i].size()==n-1){
				id=i;break;
			}
		}
	}
	for(int i=1;i<=m;i++){
		cin>>q[i].s>>q[i].t>>q[i].ox>>q[i].oy>>q[i].r;
		q[i].id=i;
	}
	if(C==3||C==4)sort(q+1,q+m+1,cmp);
	if(C==1){
		for(int i=1;i<=m;i++){
			solve1(q[i].s,q[i].t,q[i].ox,q[i].oy,q[i].r);
		}
	}
	if(C==2){
		dfs(1,0,1);
		for(int j=1;j<=17;j++)
			for(int i=1;i<=n;i++)
				fa[i][j]=fa[fa[i][j-1]][j-1];
		for(int i=1;i<=m;i++){
			solve2(q[i].s,q[i].t,q[i].ox,q[i].oy,q[i].r);
		}
	}
	if(C==3||C==4){
		int k=1;
		while(k<=m){
			int j=q[k].s;
			bitset<N> is;
			for(int u:vec[j])is[u]=1;
			is[j]=1;
			while(q[k].s==j&&k<=m){
				if(is[q[k].t])ans[q[k].id]=1;
				k++;
			}
		}
		for(int i=1;i<=m;i++)cout<<ans[i]<<'\n';
	}
}
