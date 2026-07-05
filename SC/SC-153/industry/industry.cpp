#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=1e6+5;
vector<int> a[N];
int c,n,m,d[N],rt,deep[N],dp[N][22];
void dfs(int x,int fa){
	deep[x]=deep[fa]+1;
	dp[x][0]=fa;
	int l=a[x].size();
	for(int i=0;i<l;i++)
		if(a[x][i]!=fa)dfs(a[x][i],x);
	return ;
}
int lca(int x,int y){
	if(deep[x]<deep[y])swap(x,y);
	for(int k=20;k>=0;k--)if(deep[dp[x][k]]>=deep[y])x=dp[x][k];
	if(x==y)return x;
	for(int k=20;k>=0;k--)if(dp[x][k]!=dp[y][k])x=dp[x][k],y=dp[y][k];
	return dp[x][0];
}
int len(int x,int y){
	return deep[x]+deep[y]-2*deep[lca(x,y)];
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		if(d[u])rt=u;
		if(d[v])rt=v;
		d[u]++;d[v]++;
		a[u].push_back(v);
		a[v].push_back(u);
	}
	dfs(1,0);
	cin>>m;
	if(c==1){
		for(int i=1;i<=m;i++){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(!ox){
				if(!oy){
					if(s==rt){
						if(t==rt)cout<<1;
						else cout<<(r>1);
					}
					else{
						if(t==s)cout<<1;
						else if(t==rt)cout<<(r>1);
						else cout<<(r>2);
					}
				}else{
					if(s==rt){
						if(t==rt)cout<<1;
						else cout<<1+(r>1);
					}else{
						if(t==s)cout<<1;
						else if(t==rt)cout<<1+(r>1);
						else cout<<1+(r>1)+(r>2);
					}
				}
			}
			else{
				if(!oy){
					if(s==rt){
						if(t==rt)cout<<1;
						else cout<<1+(r>1);
					}else{
						if(t==s)cout<<1;
						else if(t==rt)cout<<1+(r>1);
						else cout<<1+(r>1)+(r>2);
					}
				}else{
					if(s==rt){
						if(t==rt)cout<<1;
						else cout<<2+(r>1)*2;
					}else{
						if(t==s)cout<<1;
						else if(t==rt)cout<<2+(r>1)*2;
						else cout<<3+(r>1)*4+(r>2)*2;
					}
				}
			} 
			cout<<"\n";
		}
	}if(c==2){
		for(int j=1;j<=20;j++)
			for(int i=1;i<=n;i++)
				dp[i][j]=dp[dp[i][j-1]][j-1]; 
		for(int i=1;i<=m;i++){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(!ox){
				if(!oy)cout<<(s==t)<<"\n";
				else cout<<1;
			}
			else{
				if(!oy)cout<<1;
				else cout<<len(s,t)+1;
			} 
			cout<<"\n";
		}
	}
	return 0;
}