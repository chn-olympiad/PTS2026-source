#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
#define fi first
#define se second
#define pub push_back
#define mkp make_pair
#define all(x) x.begin(),x.end()
#define Cl(x) memset(x,0,sizeof(x))
const int N=100005;
mt19937 rng(114514);

int cid,n;
vector<int>v[N];
ll pw1[N*2],pw2[N*2];
const ll b1=138,b2=79,p1=998244353,p2=294998941;
struct hsh{
	ll h1;int len;
	hsh operator+(const int&b)const{return{(h1*b1+b)%p1,len+1};}
	hsh operator+(const hsh&b)const{
		return{(h1*pw1[b.len]+b.h1)%p1,len+b.len};
	}
	bool operator==(const hsh&b)const{
		return h1==b.h1&&len==b.len;
	}
};
hsh i2h(int v){return{v,1};}
namespace tr{
	struct nd{
		int h,va,sz;
		int ls,rs;
		hsh hs;
	};
	vector<nd>a;
	void prt(int x){
		if(!x)return;
		prt(a[x].ls);
		cerr<<(a[x].va==1?')':'(');
		prt(a[x].rs);
	}
	void init(){a.push_back({0,0,0,0,0,{0,0}});}
	int nnd(int va){
		a.push_back({(int)rng(),va,1,0,0,i2h(va)});
		return a.size()-1;
	}
	int cp(int p){return a.push_back(a[p]),a.size()-1;}
	void pup(int p){
		if(p>=a.size()||a[p].ls>=a.size()||a[p].rs>=a.size())throw;
		int tmp=a[a[p].ls].sz+a[a[p].rs].sz+1;
		a[p].sz=tmp;
		hsh tmp1=a[a[p].ls].hs+a[p].va;
		hsh tmp2=tmp1+a[a[p].rs].hs;
		a[p].hs=tmp2;
	}
	hsh qry(int p,int k){
		if(!k)return{0,0};
		if(k<=a[a[p].ls].sz)return qry(a[p].ls,k);
		if(k==a[a[p].ls].sz+1)return a[a[p].ls].hs+a[p].va;
		return (a[a[p].ls].hs+a[p].va)+qry(a[p].rs,k-a[a[p].ls].sz-1);
	}
	int get(int p,int k){
		if(!k)throw;
		if(!p)return -1;
		if(k<=a[a[p].ls].sz)return get(a[p].ls,k);
		if(k==a[a[p].ls].sz+1)return a[p].va;
		return get(a[p].rs,k-a[a[p].ls].sz-1);
	}
	int mg(int x,int y){
		if(!x||!y)return x|y;
		if(a[x].h>a[y].h){
			int p=cp(x),gm;
			gm=mg(a[p].rs,y);
			a[p].rs=gm;
			pup(p);
			return p;
		}
		int p=cp(y),gm;
		gm=mg(x,a[p].ls);
		a[p].ls=gm;
		pup(p);
		return p;
	}
	int cnt;
	int lcp(int x,int y){
		// if(++cnt%10000==0)cerr<<"lcp "<<x<<" "<<y<<" "<<cnt<<"\n";
		int l=0,r=min(a[x].sz,a[y].sz);
		while(l<r){
			int mid=l+r+1>>1;
			if(qry(x,mid)==qry(y,mid))l=mid;
			else r=mid-1;
		}
		return l;
	}
	int ad(int x){return mg(mg(nnd(2),x),nnd(1));}
	bool grt(int x,int y){
		int L=lcp(x,y);
		int vx=get(x,L+1),vy=get(y,L+1);
		return vx>vy;
	}
	bool eq(int x,int y){return a[x].hs==a[y].hs;}
}// namespace tr

int st[N*2];
int f[N];
int idx[N*2],rk[N*2];
int dfn[N],idfn[N],dcnt;
int sz[N],hv[N],top[N],dep[N];
void dfs(int now,int fa){
	// cerr<<now<<" -> "<<fa<<"\n";
	dep[now]=dep[fa]+1;
	f[now]=fa;
	sz[now]=1;
	vector<int>rts;
	for(auto i:v[now])if(i^fa){
		dfs(i,now);
		rts.push_back(st[i]);
		sz[now]+=sz[i];
		if(sz[i]>sz[hv[now]])hv[now]=i;
	}
	sort(all(rts),tr::grt);
	int tmp=0;
	for(auto i:rts)tmp=tr::mg(tmp,i);
	st[now]=tr::ad(tmp);
}
void dfs1(int now,int t){
	top[now]=t;
	dfn[now]=++dcnt;
	idfn[dcnt]=now;
	if(!hv[now])return;
	dfs1(hv[now],t);
	for(auto i:v[now])if(!dfn[i])dfs1(i,i);
}
void dfs2(int now,int fa){
	vector<pii>rts;
	vector<int>qz,hz;
	for(auto i:v[now])if(i^fa)rts.push_back({st[i],i});
	rts.push_back({st[now+n],now});
	sort(all(rts),[&](pii x,pii y){return tr::grt(x.fi,y.fi);});
	qz.resize(rts.size()),hz=qz;
	for(int i=0;i<rts.size();i++)qz[i]=tr::mg(i?qz[i-1]:0,rts[i].fi);
	for(int i=rts.size()-1;~i;i--)hz[i]=tr::mg(rts[i].fi,i==rts.size()-1?0:hz[i+1]);
	for(int i=0;i<rts.size();i++)if(rts[i].se!=now)
		st[rts[i].se+n]=tr::ad(tr::mg((i?qz[i-1]:0),(i==rts.size()-1?0:hz[i+1])));
	for(auto i:v[now])if(i^fa)dfs2(i,now);
}
struct Qr{int s,t,ox,oy,r;}qs[N];
int rrk[N],nxt[N*2];
struct qr1{int s,r,id;};
struct ch1{int s,p,v;};
struct qr2{int s,t,va,id;};
int ans[N];
namespace Tr{
	#define ls p<<1
	#define rs p<<1|1
	#define mid (l+r>>1)
	int s[N<<3];
	void add(int p,int l,int r,int k,int v){
		if(l==r){
			// cerr<<"add "<<k<<" "<<v<<"\n";
			s[p]+=v;
			return;
		}
		if(k<=mid)add(ls,l,mid,k,v);
		else add(rs,mid+1,r,k,v);
		s[p]=s[ls]+s[rs];
	}
	int qry(int p,int l,int r,int k){
		if(l==r)return l;
		if(s[ls]>=k)return qry(ls,l,mid,k);
		return qry(rs,mid+1,r,k-s[ls]);
	}
	int qs(int p,int l,int r,int L,int R){
		if(L>R)return 0;
		if(l>=L&&r<=R)return s[p];
		if(R<=mid)return qs(ls,l,mid,L,R);
		if(L>mid)return qs(rs,mid+1,r,L,R);
		return qs(ls,l,mid,L,R)+qs(rs,mid+1,r,L,R);
	}
}
int lca(int x,int y){
	while(top[x]^top[y]){
		if(dep[top[x]]<dep[top[y]])swap(x,y);
		x=f[top[x]];
	}
	return dep[x]<dep[y]?x:y;
}
int jump(int x,int y){
	while(top[x]^top[y]){
		if(dep[top[x]]<dep[top[y]])swap(x,y);
		if(f[top[x]]==y)return top[x];
		x=f[top[x]];
	}
	return hv[y];
}

void __INIT__(){ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);}
void __SOLVE__(){
	tr::init();
	cin>>cid>>n;
	for(int i=1,x,y;i<n;i++)cin>>x>>y,v[x].push_back(y),v[y].push_back(x);
	if(cid==1){
		int p=1;
		while(v[p].size()!=n-1)++p;
		int m;cin>>m;
		while(m--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			vector<int>p1,p2;
			if(!ox)p1.push_back(s);
			else if(s==t)p1.push_back(s);
			else{
				p1.push_back(s),p1.push_back(t);
				if(s!=p&&t!=p)p1.push_back(p);
			}
			if(!oy)p2.push_back(t);
			else if(s==t)p2.push_back(s);
			else{
				p2.push_back(s),p2.push_back(t);
				if(s!=p&&t!=p)p2.push_back(p);
			}
			int ans=0;
			for(auto x:p1)for(auto y:p2){
				if(x==y)++ans;
				else if(x==p)ans+=r>=2;
				else if(y==p)ans+=r>=2;
				else ans+=r>=3;
			}
			cout<<ans<<"\n";
		}
		return;
	}
	pw1[0]=1,pw2[0]=1;
	for(int i=1;i<=n*2;i++)
		pw1[i]=pw1[i-1]*b1%p1,
		pw2[i]=pw2[i-1]*b2%p2;
	dfs(1,1),dfs1(1,1),dfs2(1,1);
	for(int i=1;i<=n+n;i++)idx[i]=i;
	// cerr<<tr::a.size()<<"\n";
	if(cid!=2){
		sort(idx+1,idx+n+n+1,[&](int x,int y){return tr::grt(st[x],st[y]);});
	cerr<<"hi\n";
	nxt[n+n]=n+n;
	for(int i=n+n-1;i;i--)if(tr::eq(st[idx[i]],st[idx[i+1]]))nxt[i]=nxt[i+1];
	else nxt[i]=i;
	for(int i=1;i<=n+n;i++)rk[idx[i]]=i;
	}
	// for(int i=1;i<=n+n;i++){
	// 	cerr<<i<<": "<<idx[i]<<" \t";
	// 	tr::prt(st[idx[i]]);
	// 	cerr<<","<<nxt[i]<<"\n";
	// }
	int m;cin>>m;
	vector<qr1>q1s;
	vector<ch1>c1s;
	for(int i=1;i<=m;i++){
		cin>>qs[i].s>>qs[i].t>>qs[i].ox>>qs[i].oy>>qs[i].r;
		if(qs[i].r>1)q1s.push_back({dfn[qs[i].s],qs[i].r-1,i});
		else rrk[i]=0;
	}
	if(cid!=2){
	for(int i=1;i<=n;i++){
		for(auto j:v[i])if(j!=f[i]){
			c1s.push_back({dfn[j],rk[j+n],1});
			c1s.push_back({dfn[j]+sz[j],rk[j+n],-1});
		}
		c1s.push_back({1,rk[i],1});
		c1s.push_back({dfn[i],rk[i],-1});
		c1s.push_back({dfn[i]+sz[i],rk[i],1});
		c1s.push_back({n+1,rk[i],-1});
	}
	sort(all(c1s),[&](ch1 a,ch1 b){return a.s<b.s;});
	sort(all(q1s),[&](qr1 a,qr1 b){return a.s<b.s;});
	int q1p=0,c1p=0;
	for(int i=1;i<=n+1;i++){
		while(c1p<c1s.size()&&c1s[c1p].s==i)
			Tr::add(1,1,n+n,c1s[c1p].p,c1s[c1p].v),++c1p;
		while(q1p<q1s.size()&&q1s[q1p].s==i)
			rrk[q1s[q1p].id]=nxt[Tr::qry(1,1,n+n,q1s[q1p].r)],++q1p;
	}
	vector<qr2>q2s;
	for(int i=1;i<=m;i++)if(qs[i].oy){
		++ans[i];
		int x=qs[i].s,y=qs[i].t;
		while(top[x]^top[y]){
			if(dep[top[x]]>dep[top[y]]){
				q2s.push_back({dfn[top[x]]+n,dfn[x]+n,rrk[i],i});
				x=f[top[x]];
			}else{
				q2s.push_back({dfn[top[y]],dfn[y],rrk[i],i});
				y=f[top[y]];
			}
		}
		if(dep[x]<dep[y]){
			q2s.push_back({dfn[x]+1,dfn[y],rrk[i],i});
		}else{
			q2s.push_back({dfn[y]+1+n,dfn[x]+n,rrk[i],i});
		}
	}else if(qs[i].s==qs[i].t)++ans[i];
	else{
		int id;
		if(dfn[qs[i].s]>=dfn[qs[i].t]&&dfn[qs[i].s]<=dfn[qs[i].t]+sz[qs[i].t]-1)
			id=dfn[jump(qs[i].s,qs[i].t)]+n;
		else id=dfn[qs[i].t];
		// cerr<<i<<": "<<rrk[i]<<" "<<id<<" "<<jump(qs[i].s,qs[i].t)<<"\n";
		q2s.push_back({id,id,rrk[i],i});
	}
	// cerr<<"yuanshen\n";
	sort(all(q2s),[&](qr2 a,qr2 b){return a.va<b.va;});
	int p=0;
	while(p<q2s.size()&&q2s[p].va<1)p++;
	for(int i=1;i<=n+n;i++){
		int cur=idx[i];
		if(cur>n)cur=dfn[cur-n]+n;else cur=dfn[cur];
		// cerr<<i<<": "<<cur<<" qwq\n";
		Tr::add(1,1,n+n,cur,1);
		while(p<q2s.size()&&q2s[p].va==i){
			ans[q2s[p].id]+=Tr::qs(1,1,2*n,q2s[p].s,q2s[p].t);
			p++;
		}
	}
	}
	for(int i=1;i<=m;i++)if(!rrk[i]){
		if(qs[i].ox&&qs[i].oy)
			ans[i]=dep[qs[i].s]+dep[qs[i].t]-2*dep[lca(qs[i].s,qs[i].t)]+1;
		else if(qs[i].ox||qs[i].oy)ans[i]=1;
		else ans[i]=qs[i].s==qs[i].t;
	}
	for(int i=1;i<=m;i++)cout<<ans[i]<<"\n";
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	__INIT__();
	__SOLVE__();
	return 0;
}