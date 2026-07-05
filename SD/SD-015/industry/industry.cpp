#include<bits/stdc++.h>
#define N 100005
using namespace std;
template<typename T> void read(T &x){
	x=0;int f=0;char c=getchar();
	for(;c<'0'||c>'9';c=getchar()) f=(c=='-');
	for(;c>='0'&&c<='9';c=getchar()) x=x*10+c-'0';
	if(f) x=-x; 
}
int ty,n,m;
vector<int> ver[N];

namespace Sub1{

int p;
int getrank(int s,int t){
	if(s==p){
		if(t==p) return 1;
		return 2;
	}else{
		if(t==s) return 1;
		if(t==p) return 2;
		return 3;
	}
}
void solve(){
	for(int i=1;i<=n;i++) if(ver[i].size()==n-1) p=i;
	read(m);
	for(int i=1;i<=m;i++){
		int s,t,opx,opy,r;
		read(s),read(t),read(opx),read(opy),read(r);
		vector<int> path;
		path.push_back(s);
		if(s!=t) path.push_back(t);
		if(p!=s&&p!=t&&s!=t) path.push_back(p);
		vector<int> v1,v2;
		if(opx==0) v1.push_back(s);
		else v1=path;
		if(opy==0) v2.push_back(t);
		else v2=path;
		int ans=0;
		for(int x:v1)
			for(int y:v2)
				if(getrank(x,y)<=r) ans++;
		cout<<ans<<"\n";
	}
}

}

namespace Sub2{

int fa[N],f[N][20],dep[N];
void dfs(int x,int p){
	fa[x]=p;dep[x]=dep[p]+1;f[x][0]=p;
	for(int i=1;i<20;i++) f[x][i]=f[f[x][i-1]][i-1];
	for(int y:ver[x]) if(y!=p) dfs(y,x);
}
int lca(int x,int y){
	if(dep[x]>dep[y]) swap(x,y);
	for(int i=19;i>=0;i--) if(dep[f[y][i]]>=dep[x]) y=f[y][i];
	if(x==y) return x;
	for(int i=19;i>=0;i--) if(f[x][i]!=f[y][i]) x=f[x][i],y=f[y][i];
	return fa[x];
}

void solve(){
	dfs(1,0);
	read(m);
	for(int i=1;i<=m;i++){
		int s,t,opx,opy,r;
		read(s),read(t),read(opx),read(opy),read(r);
		if(!opx||!opy){
			if(opx||opy||s==t) puts("1");
			else puts("0");
		}else{
			int z=lca(s,t);
			cout<<dep[s]+dep[t]-2*dep[z]+1<<"\n";
		}
	}
}

}

namespace Sub3{


int fa[N],dep[N],siz[N];
int dfn[N],cd,rnk[N];
int num1[N],num2[N];
int rk[N],b[N],tot;
vector<int> sub[N];
bool cmp1(int i,int j){
	for(int k=0;k<sub[i].size()&&k<sub[j].size();k++){
		if(sub[i][k]!=sub[j][k]) return rk[sub[i][k]]<rk[sub[j][k]];
	}
	if(sub[i].size()!=sub[j].size()) return sub[i].size()<sub[j].size();
	return 0;
}
bool cmp2(int i,int j){
	return rk[i]>rk[j];
}
int insert(){
	int l=1,r=tot+1;
	while(l<r){
		int mid=(l+r)/2;
		if(cmp1(b[mid],tot+1)) l=mid+1;
		else r=mid;
	}
	if(l<=tot&&!cmp1(b[l],tot+1)&&!cmp1(tot+1,b[l])) return b[l];
	for(int i=tot;i>=l;i--) b[i+1]=b[i],rk[b[i+1]]=i+1;
	tot++;
	b[l]=tot;rk[tot]=l;
	return tot;
}
void dfs1(int x,int p){
	fa[x]=p;dep[x]=dep[p]+1;siz[x]=1;
	dfn[x]=++cd;rnk[cd]=x;
	for(int y:ver[x]) if(y!=p) dfs1(y,x),siz[x]+=siz[y];
	
	sub[tot+1].clear();
	for(int i=dfn[x]+1;i<dfn[x]+siz[x];i++){
		int y=rnk[i];
		sub[tot+1].push_back(num1[y]);
	}
	sort(sub[tot+1].begin(),sub[tot+1].end(),cmp2);
	num1[x]=insert();
}
bool check(int x,int y){
	return dfn[x]<=dfn[y]&&dfn[y]<dfn[x]+siz[x];
}
void dfs2(int x){
	for(int y:ver[x]){
		if(y==fa[x]) continue; 
		sub[tot+1].clear();
		for(int p=x;p!=1;p=fa[p]) sub[tot+1].push_back(num2[p]);
		for(int i=1;i<=n;i++)
			if(!check(y,i)&&!check(i,y)) sub[tot+1].push_back(num1[i]);
		sort(sub[tot+1].begin(),sub[tot+1].end(),cmp2);
		num2[y]=insert();
		dfs2(y);
	}
}
int rks[2005][2005];
int bin[4005];

void solve(){
	dfs1(1,0);
	dfs2(1);
	for(int i=1;i<=n;i++){
		memset(bin,0,sizeof(bin));
		bin[tot+1]++;
		for(int j=2;j<=n;j++){
			if(check(j,i)) bin[rk[num2[j]]]++;
			else bin[rk[num1[j]]]++;
		}
		for(int i=tot;i>=1;i--) bin[i]+=bin[i+1];
		rks[i][i]=1;
		for(int j=2;j<=n;j++){
			if(check(j,i)) rks[i][fa[j]]=bin[rk[num2[j]]+1]+1;
			else rks[i][j]=bin[rk[num1[j]]+1]+1;
		}
	}
	read(m);
	for(int i=1;i<=m;i++){
		int s,t,opx,opy,r;
		read(s),read(t),read(opx),read(opy),read(r);
		if(rks[s][t]<=r) puts("1");
		else puts("0");
	}
}

}

int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	read(ty),read(n);
	for(int i=1;i<n;i++){
		int x,y;
		read(x),read(y);
		ver[x].push_back(y);
		ver[y].push_back(x);
	}
	if(ty==1){
		Sub1::solve();
		return 0;
	}
	if(ty==2){
		Sub2::solve();
		return 0;
	}
	if(ty>=5&&ty<=8){
		Sub3::solve();
		return 0;
	}
	
	return 0;
}
