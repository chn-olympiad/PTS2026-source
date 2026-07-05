#include <bits/stdc++.h>
#include "perm.h"
#define mid ((l+r)>>1)
#define pb push_back
#define eb emplace_back
#define inf 1000000000
using namespace std;
using ll= long long;
const int N=30001,H=N<<2;
void init(int c, int t) {
    return;
}
int mx[H],mn[H],tmx[H],tmn[H];
void app(int u,int xmx,int xmn) {
	if(~xmx) mx[u]=max(mx[u],xmx),tmx[u]=max(tmx[u],xmx);
	if(~xmn) mn[u]=min(mn[u],xmn),tmn[u]=min(tmn[u],xmn);
}
void pushup(int u) {
	mx[u]=max(mx[u<<1],mx[u<<1|1]);
	mn[u]=min(mn[u<<1],mn[u<<1|1]);
}
void pushdown(int u) {
	app(u<<1,tmx[u],tmn[u]);
	app(u<<1|1,tmx[u],tmn[u]);
	tmx[u]=-1,tmn[u]=inf;
}
void build(int u,int l,int r,int n) {
	mx[u]=0,mn[u]=n,tmx[u]=-1,tmn[u]=inf;
	if(l==r) return;
	build(u<<1,l,mid,n);
	build(u<<1|1,mid+1,r,n);
}
void upd(int u,int l,int r,int s,int t,int xmx,int xmn) {
	if(s>t) return;
	if(s<=l&&r<=t) return app(u,xmx,xmn);
	pushdown(u);
	if(s<=mid) upd(u<<1,l,mid,s,t,xmx,xmn);
	if(t>mid) upd(u<<1|1,mid+1,r,s,t,xmx,xmn);
	pushup(u);
}
int qmx(int u,int l,int r,int s) {
	if(l==r) return mx[u];
	pushdown(u);
	if(s<=mid) return qmx(u<<1,l,mid,s);
	else return qmx(u<<1|1,mid+1,r,s);
}
int qmn(int u,int l,int r,int s) {
	if(l==r) return mn[u];
	pushdown(u);
	if(s<=mid) return qmn(u<<1,l,mid,s);
	else return qmn(u<<1|1,mid+1,r,s);
}
int n,ans[N],tmp[N];
vector<pair<pair<int,int>,int> > vec;
bool ansed[N];
int p0,now;

unordered_map<int,int> bst[N];
int cnt=0;
int qry(int l,int r) {
	if(!bst[l][r]) {
		bst[l][r]=query(l,r);
//		cnt++;
//		if(cnt>360000)cerr<<cnt<<'\n';
	}
	return bst[l][r];
}

int nxt(int l,int r,int la,int ld) {
	while(l<r) {
		const int tm=qry(p0,mid);
		if(tm>la) r=mid,now=tm;
		else l=mid+1;
	}
	return l;
}
int pre(int l,int r,int la,int rd) {
	while(l<r) {
		const int bm=(l+r+1)>>1;
		const int tm=qry(bm,rd);
		if(tm>la) l=bm,now=tm;
		else r=bm-1;
	}
	return l;
}
vector<int> ret;
vector<int> perm(int n) {
	ret.clear();
	for(int i=0;i<n;i++) bst[i].clear();
	build(1,0,n-1,n-1);
    int l=0,r=n-1;
    while(l<r) {
    	if(qry(0,mid)>0) r=mid;
    	else l=mid+1;
	}
	p0=l;
	if(p0==0) {
		ans[0]=0;
		for(int i=1;i<n;i++) {
			if(qry(0,i-1)!=qry(0,i)) ans[i]=qry(0,i-1);
			else ans[i]=-1;
		}
		set<int> bst;
		for(int i=1;i<n;i++) bst.insert(i);
		for(int i=n-1;i>=1;i--) {
			bst.erase(qry(0,i));
			if(ans[i]==-1) {
				ans[i]=*bst.rbegin();
				bst.erase(ans[i]);
			}
		}
		for(int i=0;i<n;i++)
			ret.push_back(ans[i]);//,cerr<<ans[i]<<" \n"[i==n-1];
		return ret;
	}
	fill(tmp,tmp+n,-1);
	fill(ans,ans+n,-1);
	fill(ansed,ansed+n,0);
	ans[p0]=0,ansed[0]=1;
	for(int i=0;i<=p0;i++) {
		int last=qry(i,p0),j=p0;
//		if(i<p0) if(qry(i,p0)==qry(i+1,p0)) continue;
		while(1) {
			j=nxt(j+1,n,last,i);
			if(j==n) {
				break;
			}
			upd(1,0,n-1,last+1,now-1,i,j);
			ans[j]=last,ansed[last]=1;
			last=now;
		}
		if(last<n) upd(1,0,n-1,last,last,0,i-1);
	}
	for(int j=p0;j<n;j++) {
		int last=qry(p0,j),i=p0;
//		if(j>p0) if(qry(p0,j)==qry(p0,j-1)) continue;
		while(1) {
			i=pre(-1,i-1,last,j);
			if(i==-1) {
				break;
			}
			upd(1,0,n-1,last+1,now-1,i,j);
			ans[i]=last,ansed[last]=1;
			last=now;
		}
		if(last<n) upd(1,0,n-1,last,last,j+1,n-1);
	}
	vec.clear();
	for(int i=0;i<n;i++)
		if(!ansed[i])
			vec.eb(make_pair(qmx(1,0,n-1,i),qmn(1,0,n-1,i)),i);
	sort(vec.begin(),vec.end());
	int p=0;
	priority_queue<pair<int,int> > pq;
	for(int i=0;i<n;i++) if(ans[i]==-1) {
		while(p<vec.size()&&vec[p].first.first<=i) {
			pq.emplace(-vec[p].first.second,vec[p].second);
			p++;
		}
		ans[i]=pq.top().second; pq.pop();
	}
	for(int i=0;i<n;i++)
		ret.pb(ans[i]);
	return ret;
}

