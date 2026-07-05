#include<bits/stdc++.h>
using namespace std;
//2<=n<=1e5,1<=q<=1e5
int te,n,q;
vector<int>g[200005];
int sz[200005],fa[200005],deg[200005],dep[200005];
void dfs1(int x,int la){
	sz[x]=1;
	for(auto cu:g[x]){
		if(cu==la)continue;
		dep[cu]=dep[x]+1;fa[cu]=x;
		dfs1(cu,x);sz[x]+=sz[cu];
	}
}
int ffa[200005],bg[200005],en[200005],gb[200005],t0=0;
void dfs2(int x,int la){
	bg[x]=en[x]=++t0,gb[bg[x]]=x;
	if(sz[x]==1)return;
	int mx=0,w=0;
	for(auto cu:g[x]){
		if(cu==la)continue;
		if(mx<sz[cu])mx=sz[cu],w=cu;
	}
	ffa[w]=ffa[x];dfs2(w,x);en[x]=en[w];
	for(auto cu:g[x]){
		if(cu==la||cu==w)continue;
		ffa[cu]=cu;dfs2(cu,x);en[x]=en[cu];
	}
}
int lca(int x,int y){
	while(ffa[x]!=ffa[y]){
		if(dep[ffa[x]]<dep[ffa[y]])swap(x,y);
		x=fa[ffa[x]];
	}
	if(dep[x]<dep[y])return x;
	return y;
}
inline int tiao(int x,int k){
	while(dep[x]-dep[ffa[x]]+1<=k)k-=dep[x]-dep[ffa[x]]+1,x=fa[ffa[x]];
	return gb[bg[x]-k];
}
inline int dist(int x,int y){
	return dep[x]+dep[y]-2*dep[lca(x,y)]+1;
}
inline bool zux(int x,int y){
	return bg[x]<=bg[y]&&bg[y]<=en[x];
}
namespace sub{
	vector<int>luj(int x,int y){
		int l=lca(x,y);
		vector<int>vc={l};
		while(x!=l)vc.emplace_back(x),x=fa[x];
		while(y!=l)vc.emplace_back(y),y=fa[y];
		return vc;
	}
	int rt;
	int f(int x,int y){
		if(x==y)return 1;
		if(x==rt)return 2;
		if(y==rt)return 2;
		return 3;
	}
	void su1(int rr){
		rt=rr;
		while(q--){
			int s,t,ox,oy,r;
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			vector<int>v1={s},v2={t};
			if(ox)v1=luj(s,t);
			if(oy)v2=luj(s,t);
			int ans=0;
			for(auto u:v1)for(auto v:v2){
				if(f(u,v)<=r)++ans;
			}
			printf("%d\n",ans);
		}
	}
}
inline int mk(int x,int y){
	return x==fa[y]?y+n:x;
}
int dx[400005],col[400005],cc[400005],vc[400005];
int v1[400005],s1[400005],t1=0;
int ss[200005],tt[200005],xx[200005],yy[200005],rr[200005];
vector<int>vs[200005];
long long ans[200005];
int N=0;
struct fen{
	int c[400005];
	void add(int x,int s){
		while(x<=N)c[x]+=s,x+=x&-x;
	}
	int query(int x){
		int ans=0;
		while(x)ans+=c[x],x-=x&-x;
		return ans;
	}
}f1;
void dfs3(int x,int la){
	for(auto i:vs[x]){
		if(x==tt[i])ans[i]=1;
		else{
			int wz=0;
			if(zux(tt[i],x)){
				int t2=tiao(x,dep[x]-dep[tt[i]]-1);
				assert(fa[t2]==tt[i]);wz=mk(tt[i],t2);
			}else wz=mk(tt[i],fa[tt[i]]);
			if(f1.query(cc[wz]-1)<=rr[i]-2)ans[i]=1;
		}
	}
	for(auto cu:g[x]){
		if(cu==la)continue;
		f1.add(cc[mk(cu,x)],-1);
		f1.add(cc[mk(x,cu)],1);
		dfs3(cu,x);
		f1.add(cc[mk(cu,x)],1);
		f1.add(cc[mk(x,cu)],-1);
	}
}
int lj[200005],cnt[400005],dj[200005],zz[200005],zs[200005];
inline int cmk(int x,int y){
	return cc[mk(x,y)];
}
int p1[200005],p2[200005],z1[200005],z2[200005];
int d1[200005],d2[200005],q1[200005],q2[200005];
pair<int,int>pi[200005];
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&te,&n);
	for(int i=1;i<n;++i){
		int u,v;scanf("%d%d",&u,&v);
		g[u].emplace_back(v);
		g[v].emplace_back(u);
		++deg[u],++deg[v];
	}
	dep[1]=1;dfs1(1,0);
	ffa[1]=1;dfs2(1,0);
	scanf("%d",&q);
	if(te==2){
		while(q--){
			int s,t,ox,oy,r;
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			if(ox==0&&oy==0){
				if(s==t)puts("1");
				else puts("0");
				continue;
			}
			if(ox==1&&oy==1){
				printf("%d\n",dist(s,t));
				continue;
			}
			puts("1");
		}
		return 0;
	}
	if(te==1){
		int rt=0;
		for(int i=1;i<=n;++i)if(deg[i]==n-1)rt=i;
		sub::su1(rt);
		return 0;
	}
	priority_queue<pair<int,int>>pq;
	int tz=0;++tz;
	for(int i=1;i<=n;++i)for(auto cu:g[i]){
		int wz=mk(i,cu);col[wz]=tz;
		dx[wz]=deg[i]-1;
		if(!dx[wz])pq.emplace(-col[wz],wz);
	}
	while(pq.size()){
		int co=col[pq.top().second],vt=0;++t1;++N;
		while(pq.size()&&col[pq.top().second]==co){
			int wz=pq.top().second;pq.pop();cc[wz]=N;
			int x=wz,y=wz-n;
			if(wz>n)x=fa[y];
			else y=fa[x];
			for(auto cu:g[y])if(cu!=x){
				int zw=mk(y,cu);--dx[zw];
				if(v1[zw]!=t1)v1[zw]=t1,s1[zw]=0,vc[++vt]=zw;
				++s1[zw];
			}
		}
		sort(vc+1,vc+vt+1,[&](int x,int y){
			if(s1[x]==s1[y])return col[x]<col[y];
			return s1[x]<s1[y];
		});
		for(int i=1;i<=vt;){
			int j=i;
			while(j<=vt&&s1[vc[i]]==s1[vc[j]]&&col[vc[i]]==col[vc[j]])++j;
			++tz;for(int k=i;k<j;++k)col[vc[k]]=tz;
			i=j;
		}
		for(int i=1;i<=vt;++i){
			int x=vc[i];
			if(!dx[x])pq.emplace(-col[x],x);
		}
	}
	for(int i=1;i<=q;++i){
		scanf("%d%d%d%d%d",&ss[i],&tt[i],&xx[i],&yy[i],&rr[i]);
	}
	for(int i=2;i<=n;++i){
		cc[i]=N+1-cc[i];cc[i+n]=N+1-cc[i+n];
	}
	if(te<=11){
		for(int i=1;i<=q;++i)vs[ss[i]].emplace_back(i);
		for(int i=2;i<=n;++i)f1.add(cc[mk(i,fa[i])],1);
		dfs3(1,0);
		for(int i=1;i<=q;++i)printf("%lld\n",ans[i]);
		return 0;
	}
	for(int i=2;i<=n;++i)++cnt[cc[i]];
	for(int i=1;i<=N;++i)cnt[i]+=cnt[i-1];
	for(int i=1;i<=q;++i){
		int s=ss[i],t=tt[i],l=lca(s,t);
		int d=0,x=s,y=t;
		while(x!=l)lj[++d]=x,x=fa[x];
		lj[++d]=l;int dd=d;
		while(y!=l)lj[++d]=y,y=fa[y];
		reverse(lj+dd+1,lj+d+1);
		long long ans=d;
		int xz=rr[i]-1;
		for(int m=1;m<d;++m){
			z1[m]=cmk(lj[m+1],lj[m]),z2[m]=cmk(lj[m],lj[m+1]);
		}
		int dh=0;x=ss[i],y=tt[i];
		while(x!=l){
			pi[++dh]=make_pair(cmk(x,fa[x]),1);x=fa[x];
		}
		while(y!=l){
			pi[++dh]=make_pair(cmk(y,fa[y]),1);y=fa[y];
		}
		while(x!=1){
			pi[++dh]=make_pair(cmk(x,fa[x]),1);
			pi[++dh]=make_pair(cmk(fa[x],x),-1);
			x=fa[x];
		}
		sort(pi+1,pi+dh+1);
		for(int i=1;i<=dh;++i)zs[i]=zs[i-1]+pi[i].second;
		for(int u=1;u<d;++u){
			int w1=lower_bound(pi+1,pi+dh+1,make_pair(z1[u],-100))-pi-1;
			int w2=lower_bound(pi+1,pi+dh+1,make_pair(z2[u],-100))-pi-1;
			d1[u]=cnt[z1[u]-1]-zs[w1];
			d2[u]=cnt[z2[u]-1]-zs[w2];
		}
		/*
		for(int u=1;u<d;++u){
			int gs=d1[u];
			for(int t=1;t<u;++t)if(z2[t]<z1[u])++gs;
			for(int t=u-1;t>=0;--t){
				if(gs<=r)++ans;
				else break;
				gs+=(z2[t]>=z1[u]);
			}
			gs=d2[u];
			for(int t=u+1;t<d;++t)if(z1[t]<z2[u])++gs;
			for(int t=u+1;t<=d;++t){
				if(gs<=r)++ans;
				else break;
				gs+=(z1[t]>=z2[u]);
			}
		}
		*/
		--xz;
		for(int t=1;t<=d;++t){
			int p=0,l=t,r=t;
			while(l>1&&r<d){
				if(z2[l-1]<=z1[r]){
					q1[++p]=z2[l-1],q2[p]=d2[l-1];--l;
				}else{
					q1[++p]=z1[r],q2[p]=d1[r];++r;
				}
			}
			while(l>1){
				q1[++p]=z2[l-1],q2[p]=d2[l-1];--l;
			}
			while(r<d){
				q1[++p]=z1[r],q2[p]=d1[r];++r;
			}
			for(int j=1;j<=p;){
				int k=j;
				while(k<=p&&q1[k]==q1[j])++k;
				if(q2[j]+j-1<=xz)ans+=k-j;
				else break;
				j=k;
			}
		}
		/*
		for(int u=z-1;u>=1;--u){
			for(int i=1;i<d;++i)if(zz[u]<zz[i])--dj[i];
			zz[u]=mk(lj[u+1],lj[u]),dj[u]=cnt[zz[u]-1];
			for(int i=1;i<d;++i){
				if(zz[u]<zz[i])++dj[i];
				if(dj[i]<=r)++ans;
			}
		}
		for(int m=1;m<d;++m){
			if(z<=m)zz[m]=cmk(lj[m+1],lj[m]),dj[m]=cnt[zz[m]-1];
			else zz[m]=cmk(lj[m],lj[m+1]),dj[m]=cnt[zz[m]-1];
		}
		for(int u=z;u<d;++u){
			for(int i=1;i<d;++i)if(zz[u]<zz[i])--dj[i];
			zz[u]=mk(lj[u],lj[u+1]),dj[u]=cnt[zz[u]-1];
			for(int i=1;i<d;++i){
				if(zz[u]<zz[i])++dj[i];
				if(dj[i]<=r)++ans;
			}
		}
		*/
		printf("%lld\n",ans);
	}
	return 0;
}
//做人一定要学会自洽
//不要犹豫，学会敢于出手
//贪心是坏的，最后只会两头空
