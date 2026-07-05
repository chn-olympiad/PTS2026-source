#include <bits/stdc++.h>
int C,N,hd[100009],to[200009],nxt[200009],pa[100009],
a1[200009],k,p[200009],qq,aq[200009][19],sz[200009],siz[100009],at[200009],
dep[100009],dfn[100009],ac[100009][19],as[100009],M,kk;
std::vector<int> ss[200009];
struct n_t{
	int va,r,id;
};std::vector<n_t> tq[100009];
inline int id(int a,int b) {
	return a*2+b-1;
}
inline int jp(int a,int x) {
	for(int j=0;j<=16;j++) {
		if((x>>j)&1) a=ac[a][j];
	}
	return a;
}
inline int lca(int a,int b) {
	if(dep[a]<dep[b]) std::swap(a,b);
	int ww=dep[a]-dep[b];
	for(int j=16;j>=0;j--) if((ww>>j)&1) a=ac[a][j];
	if(a==b) return a;
	for(int j=16;j>=0;j--) if(ac[a][j]!=ac[b][j]) {
		a=ac[a][j];
		b=ac[b][j];
	}
	return ac[a][0];
}
inline int cmp2(int x,int y) {
	if(x==y) return 1;
	for(int i=0;i<ss[x].size()&&i<ss[y].size();i++) {
		int as=cmp2(ss[x][i],ss[y][i]);
		if(as!=1) return as;
	}	
	if(ss[x].size()<ss[y].size()) return 0;
	if(ss[x].size()==ss[y].size()) return 1;
	return 2;
}
inline bool cmp(int x,int y) {
//	printf("%d %d\n",x,y);
	for(int j=18;j>=0;j--) {
		int p1=aq[x][j],p2=aq[y][j];
		if(sz[p1]!=sz[p2]&&p1&&p2) x=p1,y=p2;
	}
//	printf("%d %d\n",x,y);
	return (cmp2(x,y)==2);
}
void l(int u,int v) {
	to[++k]=v;nxt[k]=hd[u];hd[u]=k;
}
void dfs(int n,int f) {
	pa[n]=f;
	dep[n]=dep[f]+1;
	dfn[n]=++kk;
	siz[n]=1;
	ac[n][0]=f;
	for(int i=1;i<=16;i++) ac[n][i]=ac[ac[n][i-1]][i-1];
	int qq=0;
	for(int j=hd[n];j;j=nxt[j]) {
		if(to[j]==f) continue;
		dfs(to[j],n);
		siz[n]+=siz[to[j]];
	}
	sz[id(n,0)]=siz[n];
	sz[id(n,1)]=N-siz[n];
	for(int j=hd[n];j;j=nxt[j]) {
		if(to[j]==f) continue;
		ss[id(n,0)].push_back(id(to[j],0));
	}
	for(int j=hd[n];j;j=nxt[j]) {
		if(to[j]==f) continue;
		for(int k=hd[n];k;k=nxt[k]) {
			if(to[k]==f||(j==k)) continue;
			ss[id(to[j],1)].push_back(id(to[k],0));
		}
		if(n>1) {
			ss[id(to[j],1)].push_back(id(n,1));
		}
	}
	std::sort(ss[id(n,0)].begin(),ss[id(n,0)].end(),cmp);
}
void dfs2(int n,int f) {
	if(n>1) std::sort(ss[id(n,1)].begin(),ss[id(n,1)].end(),cmp);	
	for(int j=hd[n];j;j=nxt[j]) {
		if(to[j]==f) continue;
		dfs2(to[j],n);
	}
}
int sg[200009];
#define lb(x) ((x)&(-(x)))
void up(int n,int v) {
	while(n<=2*N) {
		sg[n]+=v;
		n+=lb(n);
	}
}
inline int qr(int n) {
	int as=0;
	while(n) {
		as+=sg[n];
		n-=lb(n);
	}
	return as;
}
void dfs3(int n,int f) {
	for(int i=0;i<tq[n].size();i++) {
		if(qr(tq[n][i].va-1)<=tq[n][i].r-2) as[tq[n][i].id]=1;
	}
	for(int j=hd[n];j;j=nxt[j]) {
		if(to[j]==f) continue;
		up(at[id(to[j],0)],-1);
		up(at[id(to[j],1)],1);
		dfs3(to[j],n);
		up(at[id(to[j],0)],1);
		up(at[id(to[j],1)],-1);
	}
}
int rt;
inline int f(int a,int b) {
	if(a==b) return 1;
	if(a==rt) return 2;
	if(b==rt) return 2;
	return 3;
}
signed main(void) {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d",&C);
	scanf("%d",&N);
	for(int i=1;i<N;i++) {
		int u,v;
		scanf("%d %d",&u,&v);
		l(u,v),l(v,u);
	}
	if(C==1) {
		rt=1;
		for(int i=1;i<=N;i++) {
			if(nxt[hd[i]]) rt=i;
		}
		scanf("%d",&M);
		while(M--) {
			int s,t,o1,o2,r;
			scanf("%d %d %d %d %d",&s,&t,&o1,&o2,&r);			
			if(s==t) {
				printf("1\n");
				continue;
			}
			int t1=0,t2=0,a[5],b[5];
			if(o1==0) {
				a[++t1]=s;
			} else {
				if(s!=rt) a[++t1]=s;
				if(t!=rt) a[++t1]=t;
				a[++t1]=rt;
			}

			if(o2==0) {
				b[++t2]=t;
			} else {
				if(s!=rt) b[++t2]=s;
				if(t!=rt) b[++t2]=t;
				b[++t2]=rt;
			}
			int cc=0;
			for(int i=1;i<=t1;i++) {
				for(int j=1;j<=t2;j++) {
					if(f(a[i],b[j])<=r) cc++;
				}
			}
			printf("%d\n",cc);
		}
		return 0;
	}
	//sort it !
	dfs(1,0);
	dfs2(1,0);
	for(int i=2;i<=N;i++) {
		p[++qq]=id(i,0);
		p[++qq]=id(i,1);
	}
	for(int i=1;i<=2*N;i++) {
		aq[i][0]=0;
		if(ss[i].size()) aq[i][0]=ss[i][0];
	}
	for(int i=1;i<=18;i++) {
		for(int j=1;j<=2*N;j++) {
			aq[j][i]=aq[aq[j][i-1]][i-1];
		}
	}
	std::sort(p+1,p+qq+1,cmp);
	int cl=1;
	for(int i=1;i<=qq;i++) {
		if(i>1&&cmp(p[i-1],p[i])) cl++;
		at[p[i]]=cl;
	//	printf("%d %d\n",p[i],at[p[i]]);
	}
//	for(int i=1;i<=2*N;i++) {
//		for(int j=0;j<ss[i].size();j++) printf("%d ",ss[i][j]);
//		printf("\n");
//	}
	scanf("%d",&M);
	for(int i=1;i<=M;i++) {
		int s,t,o1,o2,r;
		scanf("%d %d %d %d %d",&s,&t,&o1,&o2,&r);
		if(s==t) {
			as[i]=1;
			continue;
		}
		if(r==1) {
			if(o1==0&&o2==0) {
				as[i]=0;
			} else if(o1==0&&o2==1) {
				as[i]=1;
			} else if(o1==1&&o2==0) {
				as[i]=1;
			} else {
				int x=lca(s,t);
				as[i]=dep[s]+dep[t]-2*dep[x]+1;
			}
			continue;
		}
		int cc;
		if(dfn[t]<=dfn[s]&&dfn[s]<dfn[t]+siz[t]) {
			//t parent of s
			cc=jp(s,dep[s]-dep[t]-1);
			cc=id(cc,1);
		} else {
			cc=id(t,0);
		}
		tq[s].push_back((n_t){at[cc],r,i});
		//printf("?? %d\n",cc);
	}
	for(int i=2;i<=N;i++) up(at[id(i,0)],1);
	dfs3(1,0);
	for(int i=1;i<=M;i++) printf("%d\n",as[i]);
}
