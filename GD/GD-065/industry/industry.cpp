#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int n,m,c,md,de[N],fa[25][N],dp[15][15],fa1[15];
vector<int>v[N],sz[N];
void dfs(int x,int y){
	de[x]=de[y]+1,fa[0][x]=y;
	for(int i=1;i<=20;i++)fa[i][x]=fa[i-1][fa[i-1][x]];
	for(int i:v[x]){
		if(i!=y)dfs(i,x);
	}
}
void dfs1(int x,int y){
	de[x]=de[y]+1,fa1[x]=y,sz[x].clear();
	for(int i:v[x]){
		if(i!=y){
			dfs1(i,x);
			sz[x].push_back(i);
			for(int j:sz[i])sz[x].push_back(j);
		}
	}
}
int lca(int x,int y){
	int as=de[x]+de[y];
	if(de[x]>de[y])swap(x,y);
	for(int i=20;i>=0;i--){
		if(de[fa[i][y]]>=de[x])y=fa[i][y];
	}
	if(x==y)return as-de[x]*2;
	for(int i=20;i>=0;i--){
		if(fa[i][x]!=fa[i][y])x=fa[i][x],y=fa[i][y];
	}
	return as-de[x]*2+2;
}
bool cmp(int x,int y){return dp[x][y];}
int get(int x,int y){
	if(dp[x][y]!=-1)return dp[x][y];
	for(int i:sz[x]){
		for(int j:sz[x])get(i,j);
	}
	for(int i:sz[y]){
		for(int j:sz[y])get(i,j);
	}
	sort(sz[x].begin(),sz[x].end(),cmp);
	sort(sz[y].begin(),sz[y].end(),cmp);
	for(int i=0;i<min(sz[x].size(),sz[y].size());i++){
		if(get(sz[x][i],sz[y][i])==1)return dp[x][y]=1;
		if(get(sz[y][i],sz[x][i])==1)return dp[x][y]=0;
	}
	return dp[x][y]=(sz[x].size()>sz[y].size());
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1,x,y;i<n;i++){
		cin>>x>>y;
		v[x].push_back(y);
		v[y].push_back(x);
	}
	cin>>m;
	if(c==1||n<=3){
		for(int i=1;i<=n;i++){
			if(v[i].size()==n-1)md=i;
		}
		for(int i=1,s,t,ox,oy,r;i<=m;i++){
			cin>>s>>t>>ox>>oy>>r;
			vector<int>a,b;
			int as=0,f;
			a.push_back(s),b.push_back(t);
			if(ox==1&&s!=t){
				a.push_back(t);
				if(s!=md&&t!=md)a.push_back(md);
			}
			if(oy==1&&s!=t){
				b.push_back(s);
				if(s!=md&&t!=md)b.push_back(md);
			}
			for(int x:a){
				for(int y:b){
					if(x==y)f=1;
					else{
						if(y==md||x==md)f=2;
						else f=3;
					}
					as+=(f<=r);
				}
			}
			cout<<as<<"\n";
		}
		return 0;
	}
	if(c==2){
		dfs(1,0);
		for(int i=1,s,t,ox,oy,r;i<=m;i++){
			cin>>s>>t>>ox>>oy>>r;
			if(ox+oy==1)cout<<"1\n";
			else if(ox+oy==2)cout<<lca(s,t)+1<<"\n";
			else cout<<(s==t)<<"\n";
		}
		return 0;
	}
	for(int i=1,s,t,ox,oy,r;i<=m;i++){
		cin>>s>>t>>ox>>oy>>r;
		for(int j=1;j<=n;j++){
			for(int k=1;k<=n;k++)dp[j][k]=-1;
			dp[j][j]=0;
		}
		dfs1(s,0);
		int ans=1;
		for(int j=1;j<=n;j++)ans+=get(j,t);
		cout<<(ans<=r)<<"\n";
	}
	return 0;
}
