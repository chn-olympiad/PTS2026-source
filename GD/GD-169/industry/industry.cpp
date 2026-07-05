#include<cstdio>
#include<algorithm>
#define ll long long
using namespace std;
template<typename T>
void read(T &x){
	char ch=getchar();x=0;bool fg=0;
	while(ch!='-'&&(ch<'0'||ch>'9')) ch=getchar();
	if(ch=='-') fg=1,ch=getchar();
	while(ch>='0'&&ch<='9')
		x=(x<<3)+(x<<1)+ch-'0',ch=getchar();
	x=(fg?-x:x);
	return ;
}
ll n,m,k,z,x,y,s,p,ans;
int fa[100005][17];
ll dep[100005];
struct node{
	int a[2005];
	int len;
	int id;
}a[2005];
int lf[2005];
int sz[2005];
int em,e[200005],nx[200005],lt[100005],deg[100005];
void in(int xx,int yy){
	e[++em]=yy,nx[em]=lt[xx],lt[xx]=em;
	return ;
}
void dfs(int xx){
	for(int i=lt[xx];i!=0;i=nx[i]){
		if(e[i]==fa[xx][0]) continue;
		fa[e[i]][0]=xx;
		for(int j=1;j<17;j++) fa[e[i]][j]=fa[fa[e[i]][j-1]][j-1];
		dep[e[i]]=dep[xx]+1;
		dfs(e[i]);
	}
	return ;
}
int lca(int x,int y){
	if(dep[x]<dep[y]) swap(x,y);
	for(int i=16;i>=0;i--)
		if(dep[fa[x][i]]>=dep[y]) x=fa[x][i];
	if(x==y) return x;
	for(int i=16;i>=0;i--)
		if(fa[x][i]!=fa[y][i])
			x=fa[x][i],y=fa[y][i];
	return fa[x][0];
}
void dfsz(int xx,int fa){
	sz[xx]=1;
	for(int i=0;i<=n;i++) a[xx].a[i]=0;
	a[xx].len=0,a[xx].id=xx;
	bool bz=0;
	for(int i=lt[xx];i!=0;i=nx[i]){
		if(e[i]==fa) continue;
		dfsz(e[i],xx);
		sz[xx]+=sz[xx];
		bz=1;
		if(lf[e[i]]==1){
			if(a[xx].len<1) a[xx].len=1;
			a[xx].a[1]++;
		}
		else{
			a[xx].a[0]+=a[e[i]].a[0];
			a[xx].len=max(a[xx].len,a[e[i]].len+1);
			for(int j=1;j<=a[xx].len;j++){
				a[xx].a[j]+=a[e[i]].a[j]+a[e[i]].a[j-1];
			}
		}
	}
	if(bz==0) a[xx].a[0]=1,lf[xx]=1;
	return ;
}
bool operator >(node aa,node bb){
	if(aa.len!=bb.len) return (aa.len>bb.len);
	for(int i=aa.len;i>=0;i--)
		if(aa.a[i]>bb.a[i]) return 1;
	return 0;
}
bool operator ==(node aa,node bb){
	if(aa.len!=bb.len) return 0;
	for(int i=0;i<=aa.len;i++)
		if(aa.a[i]!=bb.a[i]) return 0;
	return 1;
}
bool cmp(node aa,node bb){return (aa>bb);}
int main(){
	//industry
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int tid;
	read(tid);
	read(n);
	for(int i=1;i<n;i++){
		read(x),read(y);
		deg[x]++,deg[y]++;
		in(x,y),in(y,x);
	}
	int tz;
	int s,t,ox,oy,lmt;
	read(tz);
	int rt;
	if(tid==1){
		for(int i=1;i<=n;i++){
			if(deg[i]==n-1){
				rt=i;
				break;
			}
		}
		while(tz--){
			read(s),read(t),read(ox),read(oy),read(lmt);
			ans=0;
			if(ox==0){
				if(oy==0){
					if(s==rt&&t==rt) ans=1;
					if(s==rt&&t!=rt&&lmt>=2) ans=1;
					if(s!=rt&&t==rt&&lmt>=2) ans=1;
					if(s!=rt&&t!=rt&&lmt>=3) ans=1;
				}
				else{
					ans=1;
					if(s==rt){
						if(t!=rt&&lmt>=2) ans=2;
					}
					else{
						if(lmt>=2) ans=2;
						if(t!=rt&&lmt>=3) ans=3;
					}
				}
			}
			else{
				ans=1;
				if(oy==0){
					if(s!=t&&lmt>=2) ans=2;
					if(s!=rt&&t!=rt&&s!=t&&lmt>=3) ans=3;
				}
				else{
					if(s==t) ans=1;
					else if(s!=rt&&t!=rt){
						ans=3;
						if(lmt>=2) ans+=4;
						if(lmt>=3) ans+=2;
					}
					else{
						if(lmt>=2) ans=4;
						else ans=2;
					}
				}
			}
			printf("%lld\n",ans);
		}
		return 0;
	}
	if(tid==2){
		dfs(1);
		while(tz--){
			ans=0;
			read(s),read(t),read(ox),read(oy),read(lmt);
			if(ox==0&&oy==0) ans=(s==t);
			else if(ox==1&&oy==1){
				z=lca(s,t);
				ans=dep[s]+dep[t]-2*dep[z]+1;
			}
			else ans=1;
			printf("%lld\n",ans);
		}
		return 0;
	}
	if(tid<=8){
		while(tz--){
			ans=0;
			read(s),read(t),read(ox),read(oy),read(lmt);
			dfsz(s,0);
			sort(a+1,a+n+1,cmp);
			int lt=1;
			for(int i=1;i<=n;i++){
				lt++;
				if(a[i]==a[i-1]) lt--;
				if(a[i].id==t){
					if(lt<=lmt) ans=1;
					break;
				}
			}
			printf("%d\n",ans);
		}
	}
	return 0;
}