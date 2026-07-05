#include<bits/stdc++.h>
using namespace std;
#define fr(i,a,b) for(int i=(a);i<=(b);++i)
#define rp(i,a,b) for(int i=(a);i>=(b);--i)
const int N=1e5+5;
int n,cid,m;vector<int>e[N];
namespace sub1 {
	int d[N],ans,s,t,o1,o2,r,rt;
	inline void work(int h1,int h2) {
		int rk;
		if(h1==1&&h2==1||h1==0&&h2==0||h1==2&&h2==2||h1!=1&&h2!=1&&(s==rt||t==rt)) rk=1;
		else if(h1==1) rk=2;
		else if(h2==1) rk=2;
		else rk=3;
		ans+=(rk<=r);
		return ;
	}
	inline void work(int h) {
		if(o2==0) work(t==rt?1:2,h);
		else {
			if(s==rt||t==rt) work(0,h),work(1,h);
			else work(0,h),work(2,h),work(1,h);
		}
	}
	inline void work() {
		fr(i,1,n) for(int j:e[i]) ++d[i];
		rt=0;
		fr(i,1,n) if(d[i]==n-1) rt=i;
		scanf("%d",&m);
		while(m--) {
			scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);ans=0;
			if(s==t) {
				printf("1\n");
				continue;
			}
			if(o1==0) work(s==rt);
			else {
				if(s==rt||t==rt) work(2),work(1);
				else work(0),work(2),work(1);
			}
			printf("%d\n",ans);
		}
		return ;
	}
}
namespace sub2 {
	int st[22][N<<1],s[N],dfn[N],num,p[N<<1];
	inline void dfs(int x,int fa) {
		s[x]=s[fa]+1;dfn[x]=++num;p[num]=s[x];
		for(int y:e[x]) if(y!=fa) {
			dfs(y,x);
			p[++num]=s[x];
		}
		return ;
	}
	inline int mn(int x,int y) {
		x=dfn[x];y=dfn[y];
		if(x>y) swap(x,y);
		int k=__lg(y+1-x);
		return min(st[k][x],st[k][y-(1<<k)+1]);
	}
	inline int dis(int x,int y) {
		return s[x]+s[y]-2*mn(x,y);
	}
	inline void work() {
		dfs(1,0);
		rp(i,num,1) {
			st[0][i]=p[i];
			fr(j,1,__lg(num+1-i)) st[j][i]=min(st[j-1][i],st[j-1][i+(1<<j-1)]);
		}
		scanf("%d",&m);
		while(m--) {
			int s,t,o1,o2,r;scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
			if(o1&&o2) printf("%d\n",dis(s,t)+1);
			else if(o1||o2) printf("1\n");
			else printf("%d\n",s==t);
		}
		return ;
	}
}
vector<int>bl[N];
int rk[N],RT,sz[N],s[N];vector<int>p[N],to[N];
inline bool cmp(int x,int y) {return rk[x]>rk[y];}
priority_queue<pair<int,int> >p1,p2;
inline int cp(int x,int y) {
	while(!p1.empty()) p1.pop();
	while(!p2.empty()) p2.pop();
	for(int z:bl[x]) p1.push({rk[z],z});
	for(int z:bl[y]) p2.push({rk[z],z});
	while(!p1.empty()&&!p2.empty()) {
		int x=p1.top().second,y=p2.top().second;p1.pop();p2.pop();
		if(rk[x]>rk[y]) return 1;
		if(rk[x]<rk[y]) return -1;
		for(int xx:bl[x]) p1.push({rk[xx],xx});
		for(int yy:bl[y]) p2.push({rk[yy],yy});
	}
	if(sz[x]==sz[y]) return 0;
	if(sz[x]>sz[y]) return 1;
	return -1;
}
inline void dfs(int x,int fa) {
	bl[x].clear();sz[x]=1;s[x]=s[fa]+1;to[s[x]].push_back(x);
	for(int y:e[x]) if(y!=fa) {
		dfs(y,x);sz[x]+=sz[y];
		bl[x].push_back(y);
	}
	sort(bl[x].begin(),bl[x].end(),cmp);
	return ;
}
inline void work(int x) {
	int r=m+1;
	while(r>1&&cp(p[r-1][0],x)>0) --r;
	if(r>1&&cp(p[r-1][0],x)==0) {
		p[r-1].push_back(x);rk[x]=r-1;
		return ;
	}
	rp(i,m+1,r+1) swap(p[i],p[i-1]);
	p[r].clear();p[r].push_back(x);
	++m;
	fr(i,1,m) for(int y:p[i]) rk[y]=i;
	return ;
}
int C[2005][2005];
inline void calc(int rt) {
	m=0;RT=rt;
	fr(i,1,n) vector<int>().swap(to[i]);
	dfs(rt,0);
	rp(i,n,1) for(int x:to[i]) work(x);
	int cnt=0;
	rp(i,m,1) {
		int now=cnt;
		for(int x:p[i]) C[rt][x]=cnt+1,++now;
		cnt=now;
	}
	return ;
}
int main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&cid,&n);
	fr(i,1,n-1) {int x,y;scanf("%d%d",&x,&y);e[x].push_back(y);e[y].push_back(x);}
	if(cid==1) return sub1::work(),0;
	if(cid==2) return sub2::work(),0;
	fr(i,1,n) {
		calc(i);
	}
	scanf("%d",&m);
	while(m--) {
		int s,t,o1,o2,r;
		scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
		printf("%d\n",C[s][t]<=r);
	}
	return 0;
}