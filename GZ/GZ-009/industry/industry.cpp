//GZ-009 贵阳市第一中学 甘梓辰
#include<bits/stdc++.h>
#define int long long
#define ll long long
using namespace std;
int c;
int n,m,tot,head[100005];
struct edge{
	int to,ne;
}e[200005];
void add(int u,int v){
	tot++;e[tot].to=v;e[tot].ne=head[u];head[u]=tot;
}
int d[100005],s,t,ox,oy,r;
int check(int x,int y,int rt,int r){
	if(x==y||r>2){
		return 1;
	}
	if(x==rt){
		if(r==2){
			return 1;
		}else{
			return 0;
		}
	}
	if(r==2){
		if(y==rt){
			return 1;
		}
		return 0;
	}else{
		return 0;
	}
}
void solve1(){
	int rt=0;
	for(int i=1;i<=n;i++){
		if(d[i]>1){
			rt=i;
			break;
		}
	}
	while(m--){
		cin>>s>>t>>ox>>oy>>r;
		int N=0,M=0,px[4],py[4];
		if(ox){
			if(s!=t){
				if(s==rt||t==rt){
					px[++N]=s;px[++N]=t;
				}else{
					px[++N]=s;px[++N]=t;px[++N]=rt;
				}
			}else{
				px[++N]=s;
			}
		}else{
			px[++N]=s;
		}
		if(oy){
			if(s!=t){
				if(s==rt||t==rt){
					py[++M]=s;py[++M]=t;
				}else{
					py[++M]=s;py[++M]=t;py[++M]=rt;
				}
			}else{
				py[++M]=t;
			}
		}else{
			py[++M]=t;
		}
		int cnt=0;
		for(int i=1;i<=N;i++){
			for(int j=1;j<=M;j++){
				cnt+=check(px[i],py[j],rt,r);
			}
		}
		cout<<cnt<<endl;
	}
}
int dep[100005],T,dfn[100005],to[100005],st[100005],ed[100005],eu[200005],E,f[200005][20],lg2[200005];
void dfs(int u,int fa){
	dfn[u]=++T;
	to[dfn[u]]=u;
	eu[++E]=dfn[u];
	st[u]=E;
	for(int i=head[u];i;i=e[i].ne){
		int v=e[i].to;
		if(v==fa){
			continue;
		}
		dep[v]=dep[u]+1;
		dfs(v,u);
		eu[++E]=dfn[u];
	}
	ed[u]=E;
}
int lca(int u,int v){
	int l=min(st[u],st[v]),r=max(ed[u],ed[v]);
	int lg=lg2[r-l+1];
	return to[min(f[l][lg],f[r-(1<<lg)+1][lg])];
}
void solve2(){
	dfs(1,0);
	lg2[0]=-1;
	for(int i=1;i<=E;i++){
		f[i][0]=eu[i];
		lg2[i]=lg2[i>>1]+1;
	}
	for(int i=1;i<20;i++){
		for(int j=1;j+(1<<i)-1<=E;j++){
			f[j][i]=min(f[j][i-1],f[j+(1<<(i-1))][i-1]);
		}
	}
	while(m--){
		cin>>s>>t>>ox>>oy>>r;
		if(ox+oy==2){
			int x=lca(s,t);
			x=dep[s]+dep[t]-2*dep[x]+1;
			cout<<x<<endl;
		}else if(ox+oy==1){
			cout<<1<<endl;
		}else{
			if(s==t){
				cout<<1<<endl;
			}else{
				cout<<0<<endl;
			}
		}
	}
}
void solve3(){
}
void dfs0(int u,int fa){
	dep[u]=0;
	for(int i=head[u];i;i=e[i].ne){
		int v=e[i].to;
		if(v==fa){
			continue;
		}
		dfs0(v,u);
		dep[u]=max(dep[u],dep[v]+1);
	}
}
int p[200005],rank[2005],vis[2005];
bool cmp2(int a,int b){
	return rank[a]>rank[b];
}
bool cmp(int a,int b){
	return dep[a]<dep[b];
}
vector<int> son[2005];
int ql[2005],qr[2005],fa[2005],mn[2005];
vector<pair<int,int> > SA;
void chk(int x){
	if(!vis[x]){
		vis[x]=1;
		sort(son[x].begin(),son[x].end(),cmp2);
	}
}
int find(int x){
	return x==fa[x]?x:fa[x]=find(fa[x]);
}
void Sort(int l,int r){
	if(l==r){
		return ;
	}
	int mid=(l+r)>>1;
	Sort(l,mid);
	Sort(mid+1,r);
	int pl=0,pr=0;
	for(int i=l;i<=mid;i++){
		ql[++pl]=p[i];
	}
	for(int i=mid+1;i<=r;i++){
		qr[++pr]=p[i];
	}
	for(int i=r;i>=l;i--){
		if(!pr){
			p[i]=ql[pl--];
		}else if(!pl){
			p[i]=qr[pr--];
		}else{
			int x=ql[pl],y=qr[pr];
			if(dep[x]<dep[y]){
				p[i]=qr[pr--];
			}else if(dep[x]>dep[y]){
				p[i]=ql[pl--];
			}else{
				chk(x);chk(y);
				int flag=1;
				for(int j=1;j<min(son[x].size(),son[y].size());j++){
					if(find(son[x][j])==find(son[y][j])){
						continue;
					}
					if(rank[son[x][j]]>rank[son[y][j]]){
						p[i]=ql[pl--];
					}else{
						p[i]=qr[pr--];
					}
					flag=0;
					break;
				}
				if(flag){
					if(son[x].size()>son[y].size()){
						p[i]=ql[pl--];
					}else if(son[x].size()<son[y].size()){
						p[i]=qr[pr--];
					}else{
						p[i]=qr[pr--];
						x=find(x);y=find(y);
						fa[x]=y;
					}
				}
			}
		}
		rank[p[i]]=i;
	}
}
void solve4(){
	for(int i=1;i<=n;i++){
		p[i]=i;
		for(int j=head[i];j;j=e[j].ne){
			son[i].push_back(e[j].to);
		}
	}
	while(m--){
		cin>>s>>t>>ox>>oy>>r;
		dfs0(s,0);
		sort(p+1,p+1+n,cmp);
		for(int i=1;i<=n;i++){
//			cout<<p[i]<<":"<<dep[i]<<" ";
			vis[i]=0;
			rank[p[i]]=i;
			fa[i]=i;
			mn[i]=rank[i];
		}
//		cout<<endl;
		int lst=1;
		for(int i=1;i<=n;i++){
			if(dep[p[i]]!=dep[p[lst]]){
//			cout<<lst<<" "<<i-1<<endl;
				Sort(lst,i-1);
				for(int j=lst;j<i;j++){
					mn[find(p[j])]=rank[p[j]];
				}
				for(int j=lst;j<i;j++){
					rank[p[j]]=mn[find(p[j])];
				}
				lst=i;
//		for(int i=1;i<=n;i++){
//			cout<<p[i]<<" ";
//		}cout<<endl;
//		for(int i=1;i<=n;i++){
//			cout<<n-rank[i]+1<<" ";
//		}cout<<endl;
			}
		}
		Sort(lst,n);
		for(int j=lst;j<=n;j++){
			mn[find(p[j])]=rank[p[j]];
		}
		for(int j=lst;j<=n;j++){
			rank[p[j]]=mn[find(p[j])];
		}
//		cout<<lst<<" "<<n<<endl;
//		for(int i=1;i<=n;i++){
//			cout<<n-rank[i]+1<<" ";
//		}cout<<endl;
		if(n-rank[t]+1<=r){
			cout<<1<<'\n';
		}else{
			cout<<0<<'\n';
		}
	}
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c;
//	c=2;
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		add(u,v);
		add(v,u);
		d[u]++;
		d[v]++;
	}
	cin>>m;
//	m=20;
	if(c<=1){
		solve1();
	}else if(c<=2){
		solve2();
	}else if(c<=4){
		solve3();
	}else{
		solve4();
	}
	return 0;
}

