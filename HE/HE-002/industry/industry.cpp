#include<bits/stdc++.h>
#define ll long long
//#define int long long 
#define lep(a,b,c) for(int a=(b);a<=(c);a++)
using namespace std;
const int N=2e5+500;
ll read() {
	ll x=0;short f=1;char c=getchar();
	while(c<'0'||c>'9') { if(c=='-')f=-1;c=getchar(); }
	while(c>='0'&&c<='9') { x=x*10+c-'0';c=getchar(); }
	return x*f;
}
mt19937 rd(time(0));
bool MB_1;

int cid,n,m;

struct Edge { int u,v; }e[N];
vector<int > b[N];

int rt;

inline int get_rk(int x,int y) {
	if(x==rt) {
		if(y==rt) return 1;
		else return 2;
	}
	else {
		if(x==y) return 1;
		else if(y==rt) return 2;
		else return 3;
	}
}

int son[N],dep[N],fa[N],top[N],sz[N],sa[N];

void dfs1(int p,int fat) {
	dep[p]=dep[fa[p]=fat]+1,sz[p]=1;
	for(int i:b[p]) if(i^fat) {
		dfs1(i,p);sz[p]+=sz[i];
		if(sz[i]>sz[son[p]]) son[p]=i;
	}
}
void dfs2(int p,int t) {
	top[p]=t;if(son[p]) dfs2(son[p],t);
	for(int i:b[p])if(i^fa[p]&&i^son[p]) dfs2(i,i);
}
int LCA(int x,int y) {
	while(top[x]^top[y]) {
		if(dep[top[x]]<dep[top[y]])swap(x,y);
		x=fa[top[x]]; 
	}
	return dep[x]<dep[y]?x:y;
}
int dis(int x,int y) { return dep[x]+dep[y]-2*dep[LCA(x,y)]; }

vector<int > pa,A,B;
void get_pa(int x,int y) {
	A.clear(),B.clear();
	int lc=LCA(x,y);
	while(x^lc) A.push_back(x),x=fa[x];
	while(y^lc) B.push_back(y),y=fa[y];
	A.push_back(lc); 
	reverse(B.begin(),B.end());
	for(int i:B) A.push_back(i);
}

int zou() {
	int nw=A[0];
	if(b[nw].size()==1) {
		lep(i,1,(int)A.size()-1) {
			if(b[A[i]].size()==2) nw=A[i];
			else break;
		}
	}
	return nw;
}

int d[N],f[2020][2020],id[N],rk[N];
void df(int p,int fat) {
	d[p]=1;fa[p]=fat;
	for(int i:b[p])if(i^fat) {
		df(i,p);
		d[p]=max(d[i]+1,d[p]);
	}
}

void Df(int p,int fat,vector<int > &a) {
a.push_back(p);
for(int i:b[p])if(i^fat) Df(i,p,a); 
}

vector<int > s1,s2;
bool cp(int x,int y) {
	return sa[x]>sa[y];
}
bool cmp(int x,int y) {
	s1.clear(),s2.clear();
	for(int i:b[x]) if(i^fa[x]) Df(i,x,s1);
	for(int i:b[y]) if(i^fa[y]) Df(i,y,s2);
	sort(s1.begin(),s1.end(),cp);
	sort(s2.begin(),s2.end(),cp);
	int lm=min((int)s1.size(),(int)s2.size());
	lep(i,0,lm-1) {
		if(sa[s1[i]]!=sa[s2[i]]) return sa[s1[i]]<sa[s2[i]];
	}
	return s1.size()<s2.size();
}

bool MB_2;

signed main() {
	cerr<<fabs(&MB_1-&MB_2)/1024/1024<<"MB\n";
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>cid>>n;
	lep(i,1,n-1) {
		int x=read(),y=read();
		b[x].push_back(y),b[y].push_back(x);
	}
	if(cid==1) {
		rt=0;
		lep(i,1,n) if((int)b[i].size()==n-1) rt=i;
//		cout<<rt<<'\n'; 
		cin>>m;
		vector<int > X,Y;
		lep(i,1,m) {
			int s=read(),t=read(),ox=read(),oy=read(),r=read();
			if(s==t) { printf("1\n");continue; }
			X.clear(),Y.clear();
			if(ox==0) X.push_back(s);
			else {
				X.push_back(s),X.push_back(t);
				if(s!=rt&&t!=rt) X.push_back(rt);
			}
			if(oy==0) Y.push_back(t);
			else {
				Y.push_back(s),Y.push_back(t);
				if(s!=rt&&t!=rt) Y.push_back(rt);
			}
			int ans=0;
			for(int j:X) for(int z:Y) {
				ans+=(get_rk(j,z)<=r);
			}
			printf("%d\n",ans);
		}
	}
	else if(cid<=4) {
		dfs1(1,0),dfs2(1,1);
		cin>>m;
		lep(i,1,m) {
			int s=read(),t=read(),ox=read(),oy=read(),r=read();
			if(s==t) { printf("1\n");continue; }
//			get_pa(s,t);
			if(ox==0&&oy==0) {
				int res=0;
//				int nw=zou();
				printf("%d\n",res);
			}
			else if(ox==1&&oy==1) {
				int res=dis(s,t)+1;
//				int nw=zou();
				printf("%d\n",res);
			}
			else if(ox==1&&oy==0) {
				int res=1;
//				int nw=zou();
				printf("%d\n",res);
			}
			else if(ox==0&&oy==1) {
				int res=1;
//				int nw=zou();
				printf("%d\n",res);
			}
		}
	}
	else {
		lep(e,1,n) {
			df(e,0);
			lep(i,1,n) id[i]=i,rk[i]=0;
			sort(id+1,id+1+n,[&](int x,int y){ return d[x]>d[y]; });
			lep(i,1,n) {
				rk[i]=id[i];
				sort(rk+1,rk+1+i,cmp);
				int rnk=0;
				sa[rk[1]]=++rnk;
				lep(j,2,i) {
					if(cmp(rk[j],rk[j-1])==cmp(rk[j-1],rk[j])) sa[rk[j]]=rnk;
					else sa[rk[j]]=++rnk;
				}
			}
			lep(i,1,n) f[e][i]=sa[i];
		}
		cin>>m;
		lep(i,1,m) {
			int s=read(),t=read(),ox=read(),oy=read(),r=read();
			if(f[s][t]<=r) printf("1\n");
			else printf("0\n");
		}
	}
	return 0;
}
