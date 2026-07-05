#include<bits/stdc++.h>
#define pii pair<int,int>
#define pll pair<ll,ll>
#define fst first
#define snd second
typedef long long ll;
using namespace std;
ll R(){
    ll w=0,f=1;char c=getchar();
    while(c<'0'||c>'9'){if(c=='-') f=-f;c=getchar();}
	while(c>='0'&&c<='9'){w=w*10-'0'+c;c=getchar();}
	return w*f;
}
void W(ll x){
	if(x<0) putchar('-'),x=-x;
	if(x>9) W(x/10);
	putchar('0'+x%10);
}
int const N=1e5+10,M=2e3+10;
int f[M][M],n,m,vis[N];
vector<int> vt[N];
struct node{
	int s,t,os,ot,r;
}que[N];
// namespace sub3{
// 	vector<int> g[N],tmp,son[N];
// 	int rt,jmp[M][M],mx[M];
// 	int cmp(int u,int v){
// 		if(son[u].size()==0&&son[v].size()==0){
// 			return 0;
// 		}
// 		if(son[u].size()==0){
// 			if(son[v].size()==1&&f[rt][v]==1) return 0;
// 			return 1;
// 		}
// 		if(son[v].size()==0){
// 			if(son[u].size()==1&&f[rt][u]==1) return 0;
// 			return 2;
// 		}
// 		for(int i=0;i<son[u].size()&&i<son[v].size();i++){
// 			int u=son[u][i],v=son[v][i];
// 			if(f[rt][u]<f[rt][v]) return 1;
// 			else if(f[rt][u]>f[rt][v]) return 2;
// 		}
// 		if(son[u].size()<son[u].size()) return 1;
// 		if(son[u].size()>son[u].size()) return 2;
// 		return 0;
// 	}
// 	void ins(int u,int &k){
// 		if(tmp.size()==0){
// 			f[rt][u]=1;
// 		}
// 		else{
// 			if(cmp(tmp.back(),u)!=0) ++k;
// 			f[rt][u]=k;
// 		}
// 		tmp.push_back(u);
// 	}
// 	void mg(int u,int v,int rt){
// 		int i=0,j=0,szu=(int)(g[u].size())-1,szv=(int)(g[v].size())-1;
// 		vector<int> ().swap(tmp);
// 		int k=1;
// 		while(i<szu&&j<szv){
// 			if(cmp(g[i],g[j])<=1) ins(g[i++],k);
// 			else ins(g[j++],k);
// 		}
// 		while(i<szu) ins(g[i++],k);
// 		while(j<szv) ins(g[j++],k);
// 		g[u].swap(tmp);
// 	}
// 	void dfs(int u,int fa,int rt){
// 		jmp[rt][u]=fa;
// 		vector<int>().swap(son);
// 		for(auto v:vt[u]){
// 			if(v==fa) continue;
// 			dfs(v,u,rt);
// 			son[u].push_back(v);
// 		}
// 		int sz=son[u].size();
// 		if(sz==0){
// 			f[rt][u]=1;
// 			g[u].push_back(u);
// 			return;
// 		}
// 		if(sz==1){
// 			for(auto v:vt[u]){
// 				if(v!=fa) g[u]=g[v],sz=v;
// 			}
// 			f[rt][u]=f[rt][sz];
// 			g[u].push_back(u);
// 			return;
// 		}
// 		for(auto v:vt[u]){
// 			if(v!=fa) g[u]=g[v],sz=v;
// 		}
// 		for(auto v:vt[u]){
// 			if(v!=fa&&v!sz){
// 				mg(u,v,rt);
// 			}
// 		}
// 		f[rt][u]=f[rt][sz];
// 		g[u].push_back(u);

// 	}
// 	int tag[N],tg=0;
// 	int qry(node Q){
// 		int s=Q.s,t=Q.t,ox=Q.os,oy=Q.ot,r=Q.r,ans=0;
// 		for(int i=1;i<=n;i++) vis[i]=tag[i]=0;
// 		int u=s,flg=0;
// 		while(u){
// 			tag[u]^=1;
// 			u=jmp[1][u];
// 		}
// 		u=t;
// 		while(u){
// 			if(tag[u]){
// 				if(flg) tag[u]^=1;
// 				else flg=1;
// 			}
// 			else tag[u]^=1;
// 			u=jmp[1][u];
// 		}
// 		if(ox==0) vis[s]|=1;
// 		else for(int i=1;i<=n;i++) if(tag[i]) vis[i]|=1;
// 		if(oy==0) vis[t]|=2;
// 		else for(int i=1;i<=n;i++) if(tag[i]) vis[i]|=2;
// 		for(int i=1;i<=n;i++){
// 			if(vis[i]&1){
// 				for(int j=1;j<=n;j++){
// 					if(vis[j]&2){
// 						if(mx[i]-f[i][j]+1<=r) ans++;
// 					}
// 				}
// 			}
// 		}
// 		return ans;
// 	}
// 	void solve(){
// 		for(int i=1;i<=n;i++){
// 			rt=i;
// 			dfs(i,0,i);
// 			mx[i]=0;
// 			for(int j=1;j<=n;j++) mx[i]=max(mx[i],f[i][j]);
// 		}
// 		for(int i=1;i<=m;i++){
// 			printf("%d\n",qry(que[i]));
// 		}
// 	}
// }
namespace sub1{
	int rt;
	int getrk(int u,int v){
		if(u==rt){
			return 1+(u!=v);
		}
		else{
			if(u==v) return 1;
			if(v==rt) return 2;
			return 3;
		}
	}
	vector<int> tmp;
	void solve(int _rt){
		rt=_rt;
		for(int i=1;i<=m;i++){
			vector<int>().swap(tmp);
			int s=que[i].s,t=que[i].t,ox=que[i].os,oy=que[i].ot,r=que[i].r,ans=0;
			if(s==t) tmp.push_back(s);
			else if(s==rt||t==rt){
				tmp.push_back(s);
				tmp.push_back(t);
			}
			else{
				tmp.push_back(s);
				tmp.push_back(t);
				tmp.push_back(rt);
			}
			if(ox==0&&oy){
				for(auto u:tmp){
					ans+=getrk(s,u)<=r;
				}
			}
			if(ox&&oy==0){
				for(auto u:tmp){
					ans+=getrk(u,t)<=r;
				}
			}
			if(ox&&oy){
				for(auto u:tmp){
					for(auto v:tmp){
						ans+=getrk(u,v)<=r;
					}
				}
			}
			if(ox==0&&oy==0){
				ans=getrk(s,t)<=r;
			}
			printf("%d\n",ans);
		}
	}
}
namespace sub2{
	int dep[N],f[N][22];
	void dfs(int u,int fa){
		dep[u]=dep[fa]+1,f[u][0]=fa;
		for(int i=1;(1<<i)<dep[u];i++) f[u][i]=f[f[u][i-1]][i-1];
		for(auto v:vt[u]){
			if(v!=fa) dfs(v,u);
		}
	}
	int LCA(int u,int v){
		if(dep[u]<dep[v]) swap(u,v);
		for(int i=20;i>=0;i--){
			if(dep[f[u][i]]>=dep[v]) u=f[u][i];
		}
		if(u==v) return u;
		for(int i=20;i>=0;i--){
			if(f[u][i]!=f[v][i]) u=f[u][i],v=f[v][i];
		}
		return f[u][0];
	}
	void solve(){
		// cerr<<"123123"<<endl;
		dfs(1,0);
		for(int i=1;i<=m;i++){
			int s=que[i].s,t=que[i].t,ox=que[i].os,oy=que[i].ot,r=que[i].r,ans=0;
			int lca=LCA(s,t),len=dep[s]+dep[t]-2*dep[lca]+1;
			int cnt=(vt[s].size()==1)+(vt[t].size()==1);
			// if(i==1) cerr<<lca<<' '<<len<<' '<<cnt<<endl;
			if(ox==0&&oy==0){
				ans=(s==t);
			}
			if(ox==0&&oy){
				ans=1;
			}
			if(ox&&oy==0){
				ans=1;
			}
			if(ox&&oy){
				ans=len;
			}
			printf("%d\n",ans);
		}
	}
}
int deg[N];
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int _id=R();n=R();
	int flg=1;
	for(int i=1;i<n;i++){
		int u=R(),v=R();
		vt[u].push_back(v);
		vt[v].push_back(u);
		deg[u]++,deg[v]++;
	}
	m=R();
	for(int i=1;i<=m;i++){
		int s=R(),t=R(),ox=R(),oy=R(),r=R();
		flg&=(r==1);
		que[i]={s,t,ox,oy,r};
	}
	for(int i=1;i<=n;i++){
		if(deg[i]==n-1){
			// cerr<<"sub1\n";
			sub1::solve(i);
			return 0;
		}
	}
	if(flg){
		// cerr<<"sub2\n";
		sub2::solve();
		return 0;
	}
	if(_id>=5&&_id<=8){
		// sub3::solve();
	}
    return 0;
}