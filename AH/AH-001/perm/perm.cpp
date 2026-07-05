#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
#define fr(i,a,b) for(int i=(a);i<=(b);++i)
#define rp(i,a,b) for(int i=(a);i>=(b);--i)
int fl;
void init(int c, int t) {
	if(c>=11&&c<=12) fl=1;
	return;
}
int n;
unordered_map<long long,int>mp;
inline int que(int x,int y) {
	--x;--y;
	if(x==0&&y==n-1) return n;
	long long id=x*1ll*n+y;
	if(mp.count(id)) return mp[id];
	return (mp[id]=query(x,y));
}
struct node {
	int l,r,id;
	bool operator<(const node &u) const {return r-l<u.r-u.l;}
}a[30005];
inline void upd(int x,int l,int r) {
	a[x].l=max(a[x].l,l);
	a[x].r=min(a[x].r,r);
}
int fa[30005],p[30005];
inline int find(int x) {return fa[x]==x?x:(fa[x]=find(fa[x]));}
std::vector<int> perm(int N) {
	n=N;
	fr(i,0,n-1) a[i]={1,n,i};
	int l=1,r=n;mp.clear();
	while(l<=r) {
		int mid=(l+r)>>1;
		if(que(1,mid)>0) r=mid-1;
		else l=mid+1;
	}
	int rt=l;
	l=r=rt;upd(0,rt,rt);
	int lt;lt=rt;
	int now=1;
	if(fl) {
		while(now<n) {
			if(l>1&&que(l-1,r)>now) upd(now,l-1,l-1),--l;
			else upd(now,r+1,r+1),++r;
			++now;
		}
	}
	else {
		while(now<n) {
			int g=0;
			fr(h,1,min(l-1,n-r)) {
				int ll=l-h,rr=r+h;
				if(que(ll,rr)>now) {
					g=h;
					break;
				}
			}
			if(!g) {
				int h=min(l-1,n-r);
				if(l-1<n-r) {
					r+=h+1;
					for(;r<=n;++r) {
						int d=que(l,r);
						if(d>now) {
							fr(k,now+1,d-1) upd(k,l,r);
							upd(now,r,r);
							now=d;
							rp(t,l-1,1) {
								if(que(t,r)>now) {
									d=que(t,r);
									fr(k,now+1,d-1) upd(k,t,r);
									upd(now,t,t);now=d;
									if(now==que(1,r)) {
										l=t;
										break;
									}
								}
							}
							break;
						}
					}
				}
				else {
					l-=h+1;
					for(;l;--l) {
						int d=que(l,r);
						if(d>now) {
							fr(k,now+1,d-1) upd(k,l,r);
							upd(now,l,l);
							now=d;
							fr(t,r+1,n) {
								if(que(l,t)>now) {
									d=que(l,t);
									fr(k,now+1,d-1) upd(k,l,t);
									upd(now,t,t);now=d;
									if(now==que(l,n)) {
										r=t;break;
									}
								}
							}
							break;
						}
					}
				}
			}
			else {
				int h=g;
				int x=que(l-h,r);
				if(x>now) {
					fr(k,now+1,x-1) upd(k,l-h,r);
					upd(now,l-h,l-h);now=x;l-=h;
					fr(t,r+1,r+h) {
						if(que(l,t)>now) {
							int d=que(l,t);
							fr(k,now+1,d-1) upd(k,l,t);
							upd(now,t,t);
							now=d;
							if(now==que(l,r+h)) {
								r=t;break;
							}
						}
					}
				}
				else {
					x=que(l,r+h);
					fr(k,now+1,x-1) upd(k,l,r+h);
					upd(now,r+h,r+h);now=x;r+=h;
					rp(t,l-1,l-h) {
						if(que(t,r)>now) {
							int d=que(t,r);
							fr(k,now+1,d-1) upd(k,t,r);
							upd(now,t,t);now=d;
							if(now==que(l-h,r)) {
								l=t;break;
							}
						}
					}
				}
			}
		}
	}
	sort(a,a+n);
	fr(i,1,n) fa[i]=i;
	fr(i,0,n-1) {
		int x=find(a[i].l);
		p[x]=a[i].id;fa[x]=x+1;
	}
	vector<int>ans;
	fr(i,1,n) ans.push_back(p[i]);
	return ans;
}
