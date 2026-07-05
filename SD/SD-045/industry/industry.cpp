#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>
#define F first
#define S second
#define mkp make_pair
#define bug cout<<"---\n";

int c,n,m;
struct node{
	int v,nxt;
}e[201000];
int tot,head[101000];
void add(int x,int y){
	e[++tot]={y,head[x]};
	head[x]=tot;
}
struct C_1{
	int Rt;
	void built(){
		for(int i=1;i<=n;i++){
			int cnt=0;
			for(int j=head[i];j;j=e[j].nxt){
				cnt++;
			}
			if(cnt!=1) Rt=i;
		}
	}
	int Dist(int x,int y){
		if(x==y) return 1;
		if(x==Rt||y==Rt) return 2;
		return 3;
	}
}c1;

struct C_2{
	int fa[101000][22],dep[101000],T_cnt=0;
	void dfs(int x,int baba){
		T_cnt++;
//		cout<<x<<" "<<baba<<"\n";
		if(dep[x]==0) dep[x]=1;
		fa[x][0]=baba;
		for(int i=head[x];i;i=e[i].nxt){
			int y=e[i].v;
//			cout<<x<<"->"<<y<<"?\n";
			if(y==baba) continue;
			dep[y]=dep[x]+1;
			dfs(y,x);
		}
	}
	void solve(){
		for(int j=1;j<=20;j++){
			for(int i=1;i<=n;i++){
				fa[i][j]=fa[fa[i][j-1]][j-1];		
			}
		}
	}
	int gtans(int x,int y){
		int ret=dep[x]+dep[y];
		if(dep[x]<dep[y]) swap(x,y);
		for(int i=20;i>=0;i--){
			if(dep[fa[x][i]]>=dep[y]) x=fa[x][i];
		}
		int lca;
		if(x==y){
			lca=x;
		}else{
			for(int i=20;i>=0;i--){
				if(fa[x][i]!=fa[y][i]){
					x=fa[x][i];
					y=fa[y][i];
				}
			}
			lca=fa[x][0];
		}
		return ret-dep[lca]-dep[fa[lca][0]];
	}
}c2;
struct C_56{
	int rt,fa[12];
	int opt[12][12];// -1:Unsolved 0:x<y 1:x>y 2:x==y
	void build(int x){
		rt=x;
		dfs(rt,0);
		for(int i=1;i<=n;i++){
			for(int j=1;j<=n;j++) opt[i][j]=-1;
			opt[i][i]=2;
		}
	}
	void dfs(int x,int baba){
		fa[x]=baba;
		for(int i=head[x];i;i=e[i].nxt){
			int y=e[i].v;
			if(y==baba) continue;
			dfs(y,x);
		}
	}
	int cmp(int x,int y){
		if(opt[x][y]!=-1) return opt[x][y];
		vector<int>vx,vy;
		for(int i=head[x];i;i=e[i].nxt){
			int z=e[i].v;
			if(z==fa[x]) continue;
			vx.push_back(z);
		}for(int i=head[y];i;i=e[i].nxt){
			int z=e[i].v;
			if(z==fa[y]) continue;
			vy.push_back(z);
		}
		int len1=vx.size(),len2=vy.size();
		for(int i=0;i<len1;i++){
			for(int j=i+1;j<len1;j++){
				if(opt[vx[j]][vx[i]]==-1) opt[vx[j]][vx[i]]=cmp(vx[j],vx[i]);
				if(opt[vx[j]][vx[i]]==1) swap(vx[j],vx[i]);
			}
		}
		for(int i=0;i<len2;i++){
			for(int j=0;j<len2;j++){
				if(opt[vy[j]][vy[i]]==-1) opt[vy[j]][vy[i]]=cmp(vy[j],vy[i]);
				if(opt[vy[j]][vy[i]]==1) swap(vy[j],vy[i]);
			}
		}
		for(int i=0;i<max(len1,len2);i++){
			if(i==len1) return opt[x][y]=0;
			else if(i==len2) return opt[x][y]=1;
			if(opt[vx[i]][vy[i]]==-1) opt[vx[i]][vy[i]]=cmp(vx[i],vy[i]);
			if(opt[vx[i]][vy[i]]==1) return opt[x][y]=1;
			if(opt[vx[i]][vy[i]]==0) return opt[x][y]=0;
		}return opt[x][y]=2;
	}
}c56[12];
signed main(){
//	ios::sync_with_stdio(0);cin.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
//	system("fc industry.out industry8.ans");return 0;
	cin>>c;
	c=1;
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		add(u,v);
		add(v,u);
	}
	cin>>m;
	if(c==1){
		c1.built();
		for(int i=1;i<=m;i++){
			int s,t,ox,oy,r,ans=0;
			cin>>s>>t>>ox>>oy>>r;
			if(ox==0&&oy==0){
				if(c1.Dist(s,t)<=r) ans=1;
			}else if(ox==0&&oy==1){
				ans=min(r,c1.Dist(s,t));
			}else if(ox==1&&oy==0){
				ans=min(r,c1.Dist(s,t));
			}else{
				int d=c1.Dist(s,t);
				if(r==1) ans=d;
				if(r==2) ans=d+2*(d-1);
				if(r>=3) ans=d*d;
			}
//			if(ans==8) cout<<"8 Rt="<<c1.Rt<<" "<<s<<" "<<t<<"(r="<<r<<")---\n";
//			else 
			cout<<ans<<"\n";
			
		}
	}
	if(c==2){
		c2.dfs(1,0);
		
		c2.solve();
		for(int i=1;i<=m;i++){
			int s,t,ox,oy,r,ans=0;
			cin>>s>>t>>ox>>oy>>r;
			if(ox==0&&oy==0){
				if(s==t) ans=1; 
			}else if(ox==0&&oy==1){
				ans=1;
			}else if(ox==1&&oy==0){
				ans=1;
			}else{
				ans=c2.gtans(s,t);
			}cout<<ans<<"\n";
		}
	}
	if(c==5||c==6){
		for(int i=1;i<=n;i++){
			c56[i].build(i);
		}
		for(int i=1;i<=m;i++){
			int s,t,ox,oy,r,ans=0;
			cin>>s>>t>>ox>>oy>>r;
			int cnt=1;
			for(int j=1;j<=n;j++){
				if(c56[s].opt[j][t]==-1) c56[s].opt[j][t]=c56[s].cmp(j,t);
				if(c56[s].opt[j][t]==1) cnt++;
			}
			if(cnt<=r) ans=1;
			cout<<ans<<"\n";
		}
	}
	return 0;
}

