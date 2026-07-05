#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,n,m,du[100010],fa[100010][20],dp[100010],f,st,ans;
int cnt,head[100010];
struct T{
	int to,ne;
}e[200010];
void add(int u,int v){
	e[++cnt].to=v;
	e[cnt].ne=head[u];
	head[u]=cnt;
}
//void dfs(int x,int fa,int ed){
//	st++;
//	if(x==ed){
//		f=0;
//		ans=st;
//		return;
//	}
//	for(int i=head[x];i&&f;i=e[i].ne){
//		int to=e[i].to;
//		if(to!=fa){
//			dfs(to,x,ed);
//			
//		}
//	}
//	st--;
//}
void dfs(int x,int ffa,int dep){
	fa[x][0]=ffa;
	dp[x]=dep;
	for(int i=head[x];i;i=e[i].ne){
		int to=e[i].to;
		if(to==ffa)continue;
		dfs(to,x,dep+1);
	}
}
int lne(int x,int y){
	if(dp[x]<dp[y])swap(x,y);
	int su=dp[x]-dp[y];
	for(int i=log2(dp[x]-dp[y]);i>=0;i--){
		if(dp[x]-dp[y]>=1<<i){
			x=fa[x][i];
		}
	}
	int i=14;
	while(i>=0){
		if(fa[x][i]!=fa[y][i]){
			x=fa[x][i],y=fa[y][i];
			su+=1<<(i+1);
		}
		i--;
	}
	su+=3;
	return su;
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c;
	cin>>n;
	int u,v;
	for(int i=1;i<n;i++){
		cin>>u>>v;
		du[u]++,du[v]++;
		add(u,v);
		add(v,u);
	}
	int md=0;
	for(int i=1;i<=n;i++){
		if(du[i]==n-1){
			md=i;
		}
	}
	dfs(1,0,1);
	for(int i=1;i<=14;i++){
		for(int j=1;j<=n;j++){
			fa[j][i]=fa[fa[j][i-1]][i-1];
		}
	}
	cin>>m;
	int s,t,ox,oy,r;
	for(int i=1;i<=m;i++){
		cin>>s>>t>>ox>>oy>>r;
		if(c==1){
			int su=0;
			if(ox==1&&oy==1){
				if(s==t)su=1;
				else if(s==md||t==md){
					if(r==1)su=2;
					else su=4;
				}else{
					if(r==1)su=3;
					else if(r==2)su=7;
					else su=9;
				}
			}else if(ox==1||oy==1){
				if(s==t)su=1;
				else if(s==md||t==md){
					if(r==1)su=1;
					else su=2;
				}else{
					if(r==1)su=1;
					else if(r==2)su=2;
					else su=3;
				}
			}else{
				if(s==t)su=1;
				else if((s==md||t==md)&&r>1)su=1;
				else if(r>2)su=1;
			}
			cout<<su<<"\n";
		}else if(c==2){
			if(ox==1&&oy==1){
				st=0,f=1;
				ans=lne(s,t);
			}else if(ox==1||oy==1){
				ans=1;
			}else{
				if(s==t)ans=1;
			}
			cout<<ans<<"\n";
		}
	}
	return 0;
}
