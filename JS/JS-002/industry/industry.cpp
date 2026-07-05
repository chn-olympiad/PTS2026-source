#include <bits/stdc++.h>
using namespace std;
char ST;
mt19937_64 rng(0xb6e0);
const int M1=10000000,M2=10000000;
unsigned long long PP[200005];
int n,q;
vector<int> g[100005];
int fa[100005],dep[100005],md[100005],omd[100005];
int sz[100005],son[100005],top[100005],in[100005],rnk[100005],tim;
vector<int> dd[100005];
int tot;
int id[200005],tmpid[200005];
int rtv[100005];
struct TREAP{
	int s[M2],ls[M2],rs[M2];
	unsigned long long hsh[M2];
	int tot;
	void add(int& o,int l,int r,int x,int y){
		if(!o) o=++tot;
		s[o]+=y;
		hsh[o]+=PP[x]*y;
		// if(l==1&&r==n*2){
		// 	int id=0;
		// 	for(int i=1;i<=n;++i){
		// 		if(rtv[i]==o){
		// 			id=i;
		// 			break;
		// 		}
		// 	}
		// 	cerr<<"add "<<id<<" "<<x<<" "<<y<<"\n";
		// }
		if(l==r) return;
		int mid=(l+r)>>1;
		if(x<=mid) add(ls[o],l,mid,x,y);
		else add(rs[o],mid+1,r,x,y);
	}
	int cmp(int o1,int o2,int l,int r,int banx,int bany){
		if(!o2) return 0;
		if(!o1) return 1;
		if(l==r){
			int s1=s[o1]-(banx==l);
			int s2=s[o2]-(bany==l);
			return s1<s2;
		}
		int mid=(l+r)>>1;
		unsigned long long h1=hsh[rs[o1]]-(mid+1<=banx&&banx<=r)*PP[banx];
		unsigned long long h2=hsh[rs[o2]]-(mid+1<=bany&&bany<=r)*PP[bany];
		if(h1!=h2) return cmp(rs[o1],rs[o2],mid+1,r,banx,bany);
		else return cmp(ls[o1],ls[o2],l,mid,banx,bany);
	}
}treap;
struct ChristmasTree{
	int s[M1],ls[M1],rs[M1];
	int tot;
	int add(int o,int l,int r,int x,int y){
		int no=++tot;
		ls[no]=ls[o];
		rs[no]=rs[o];
		s[no]=s[o]+y;
		o=no;
		if(l==r) return o;
		int mid=(l+r)>>1;
		if(x<=mid) ls[o]=add(ls[o],l,mid,x,y);
		else rs[o]=add(rs[o],mid+1,r,x,y);
		return o;
	}
	inline int ask(int o,int l,int r,int L,int R){
		if(!o) return 0;
		if(l>=L&&r<=R) return s[o];
		int mid=(l+r)>>1;
		if(R<=mid) return ask(ls[o],l,mid,L,R);
		if(L>mid) return ask(rs[o],mid+1,r,L,R);
		return ask(ls[o],l,mid,L,R)+ask(rs[o],mid+1,r,L,R);
	}
}tree;
int rt[100005],currt;
void read(){
	scanf("%d",&n);
	for(int i=1,x,y;i<n;++i){
		scanf("%d%d",&x,&y);
		g[x].push_back(y);
		g[y].push_back(x);
	}
}
void dfs1(int v){
	dep[v]=dep[fa[v]]+1;
	md[v]=1;
	sz[v]=1;
	for(auto to:g[v])if(to!=fa[v]){
		fa[to]=v;
		dfs1(to);
		md[v]=max(md[v],md[to]+1);
		sz[v]+=sz[to];
		if(sz[to]>sz[son[v]]) son[v]=to;
	}
	if(!son[v]) return;
	for(int i=1;i<(int)g[v].size();++i){
		if(g[v][i]==son[v]){
			swap(g[v][i],g[v][0]);
			break;
		}
	}
}
void dfs2(int v){
	in[v]=++tim;
	rnk[tim]=v;
	if(!top[v]) top[v]=v;
	if(son[v]) top[son[v]]=top[v];
	int F=omd[v]+1,S=0;
	for(auto to:g[v])if(to!=fa[v]){
		S=max(S,md[to]+1);
		if(S>F) swap(S,F);
	}
	for(auto to:g[v])if(to!=fa[v]){
		if(md[to]+1==F) omd[to]=S;
		else omd[to]=F;
		dfs2(to);
	}
}
void dfs3(int v){
	rt[v]=currt;
	for(auto to:g[v])if(to!=fa[v]){
		currt=tree.add(currt,1,n*2,id[to],-1);
		currt=tree.add(currt,1,n*2,id[to+n],1);
		dfs3(to);
		currt=rt[v];
	}
}
inline int LCA(int x,int y){
	while(top[x]!=top[y]){
		if(dep[top[x]]>dep[top[y]]) x=fa[top[x]];
		else y=fa[top[y]];
	}
	if(dep[x]<dep[y]) return x;
	else return y;
}
inline int PRE(int x,int y){
	while(top[x]!=top[y]){
		if(fa[top[x]]==y) return top[x];
		x=fa[top[x]];
	}
	return son[y];
}
inline int DIS(int x,int y){
	int L=LCA(x,y);
	return dep[x]+dep[y]-2*dep[L]+1;
}
int KFA(int x,int k){
	while(x){
		int t=top[x];
		if(dep[x]-dep[t]>=k){
			return rnk[in[x]-k];
		}
		k-=dep[x]-dep[t];
		k-=1;
		x=fa[t];
	}
	assert(0);
	return 0;
}
int Solve(int S,int T,int R){
	if(S==T) return 1<=R;
	int L=LCA(S,T);
	int val=0;
	if(T==L) val=id[PRE(S,T)+n];
	else val=id[T];
	int RNK=tree.ask(rt[S],1,n*2,val+1,n*2)+1+1;
	return RNK<=R;
}
void B00(){
	read();
	for(int i=1;i<=n*2;++i) PP[i]=rng();
	dfs1(1);
	dfs2(1);
	for(int i=2;i<=n;++i) dd[md[i]].push_back(i);
	for(int i=2;i<=n;++i) dd[omd[i]].push_back(i+n);
#define rt rtv
	for(int d=1;d<=n;++d){
		if(dd[d].empty()) continue;
		// cerr<<"d="<<d<<"\n";
		// for(auto x:dd[d]) cerr<<x<<" ";cerr<<"\n";
		sort(dd[d].begin(),dd[d].end(),[&](int x,int y){
			// cerr<<"cmp "<<x<<" "<<y<<"\n";
			int rx=x,ry=y;
			int banx=0,bany=0;
			if(x<=n){
				if(id[x+n]) banx=id[x+n];
			}else{
				if(id[x-n]) banx=id[x-n];
				rx=fa[x-n];
			}
			if(y<=n){
				if(id[y+n]) bany=id[y+n];
			}else{
				if(id[y-n]) bany=id[y-n];
				ry=fa[y-n];
			}
			int res=treap.cmp(rt[rx],rt[ry],1,n*2,banx,bany);
			return res;
		});
		// for(auto x:dd[d]) cerr<<x<<" ";cerr<<"\n";
		tmpid[dd[d][0]]=++tot;
		for(int i=1;i<(int)dd[d].size();++i){
			int x=dd[d][i-1],y=dd[d][i];
			unsigned long long vx,vy;
			if(x<=n) vx=treap.hsh[rt[x]]-PP[id[x+n]];
			else vx=treap.hsh[rt[fa[x-n]]]-PP[id[x-n]];
			if(y<=n) vy=treap.hsh[rt[y]]-PP[id[y+n]];
			else vy=treap.hsh[rt[fa[y-n]]]-PP[id[y-n]];
			if(vx!=vy) ++tot;
			tmpid[dd[d][i]]=tot;
		}
		for(int i=0;i<(int)dd[d].size();++i) id[dd[d][i]]=tmpid[dd[d][i]];
		for(int i=0;i<(int)dd[d].size();++i){
			int x=dd[d][i];
			if(x<=n){
				treap.add(rt[fa[x]],1,n*2,id[x],1);
			}else{
				treap.add(rt[x-n],1,n*2,id[x],1);
			}
		}
	}
#undef rt
	// for(int i=2;i<=n;++i) printf("%d ",id[i]);printf("\n");
	// for(int i=2;i<=n;++i) printf("%d ",id[i+n]);printf("\n");
	// exit(0);
	for(int i=2;i<=n;++i){
		currt=tree.add(currt,1,n*2,id[i],1);
	}
	dfs3(1);
	// cerr<<"DONE\n";
	scanf("%d",&q);
	while(q--){
		int S,T,OX,OY,R;
		scanf("%d%d%d%d%d",&S,&T,&OX,&OY,&R);
		if(OX==0&&OY==0){
			int ans=0;
			ans+=Solve(S,T,R);
			printf("%d\n",ans);
			continue;
		}
		if(OX==0&&OY==1){
			int ans=0;
			int L=LCA(S,T);
			if(Solve(S,L,R)){
				int l=0,r=dep[T]-dep[L];
				while(l<r){
					int mid=(l+r)>>1;
					int TT=KFA(T,mid);
					if(Solve(S,TT,R)) r=mid;
					else l=mid+1;
				}
				ans=dep[S]+dep[T]-2*dep[L]+1-l;
			}else{
				int l=0,r=dep[S]-dep[L];
				while(l<r){
					int mid=(l+r)>>1;
					int TT=KFA(S,mid);
					if(Solve(S,TT,R)) l=mid+1;
					else r=mid;
				}
				ans=l;
			}
			printf("%d\n",ans);
			continue;
		}
		vector<int> V1,V2,Chain;
		int L=LCA(S,T);
		Chain.push_back(L);
		for(int i=S;i!=L;i=fa[i]) Chain.push_back(i);
		for(int i=T;i!=L;i=fa[i]) Chain.push_back(i);
		if(OX==0) V1.push_back(S);
		else{
			for(auto x:Chain) V1.push_back(x);
		}
		if(OY==0) V2.push_back(T);
		else{
			for(auto x:Chain) V2.push_back(x);
		}
		int ans=0;
		for(auto x:V1)for(auto y:V2) ans+=Solve(x,y,R);
		printf("%d\n",ans);
	}
}
void R1(){
	read();
	dfs1(1);
	dfs2(1);
	scanf("%d",&q);
	while(q--){
		int S,T,OX,OY,R;
		scanf("%d%d%d%d%d",&S,&T,&OX,&OY,&R);
		if(S==T){
			printf("1\n");
			continue;
		}
		if(OX==0&&OY==0){
			printf("0\n");
			continue;
		}
		if(OX==0||OY==0){
			printf("1\n");
			continue;
		}
		int L=LCA(S,T);
		int ans=dep[S]+dep[T]-2*dep[L]+1;
		printf("%d\n",ans);
	}
}
char ED;
signed main(){
	// cerr<<"Memory: "<<((&ED)-(&ST))/1024.0/1024.0<<" MB\n";
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int C;
	scanf("%d",&C);
	if(C==2) R1();
	else if((C>=3&&C<=14)||C==1) B00();
	return 0;
}