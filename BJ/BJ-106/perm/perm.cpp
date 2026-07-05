#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int cc,tt;
void init(int c,int t) {
	cc=c,tt=t;
}
int q[110][110];
int sj[110][110];
int xj[110][110];
int a[30010];
map<pair<int,int>,int> mp;
void genxin(int l,int r,int cp,int n) {
	q[l][r]=cp;
	for (int i=0;i<n;i++)
		for (int j=l;j<n;j++)
			if (l<=i&&j<=r) sj[i][j]=min(sj[i][j],cp);
			else if (i<=l&&r<=j) xj[i][j]=max(xj[i][j],cp);
}
bool check(int l,int r,int k,int n) {
	if (cc<=8) {
		if (q[l][r]!=-1) return q[l][r]>=k;
		if (sj[l][r]<k) return false;
		if (xj[l][r]>=k) return true;
		int cp=query(l,r);
		genxin(l,r,cp,n);
		return cp>=k;
	} else {
		if (mp.count(make_pair(l,r))) return mp[make_pair(l,r)]>=k;
		int cp=query(l,r);
		mp[make_pair(l,r)]=cp;
		return cp>=k;
	}
}
int ask1(int l,int r,int n) {
	if (cc<=6) {
		if (q[l][r]!=-1) return q[l][r];
		if (sj[l][r]==xj[l][r]) return (q[l][r]=sj[l][r]);
		int cp=query(l,r);
		genxin(l,r,cp,n);
		return cp;
	} else {
		if (mp.count(make_pair(l,r))) return mp[make_pair(l,r)];
		int cp=query(l,r);
		mp[make_pair(l,r)]=cp;
		return cp;
	}
}
int find0(int n) {
	int l=0,r=n-1;
	for (;l<r;) {
		int mid=(l+r)>>1;
		if (check(l,mid,1,n)) r=mid;
		else l=mid+1;
	}
	return l;
}
vector<int> perm(int n) {
	if (cc>=0&&cc<=8) {
		for (int i=0;i<n;i++) {
			for (int j=0;j<n;j++) {
				q[i][j]=-1;
				sj[i][j]=1e9;
				xj[i][j]=-1;
			}
			a[i]=-1;
		}
		int zeroid=find0(n);
		a[zeroid]=0;
		int l=zeroid;
		int r=zeroid;
		int nw=1;
		for (;l>0||r<n-1;) {
			if (check(0,r,nw+1,n)) {
				for (;;) {
					if (check(l,r,nw+1,n)) break;
					l--;
				}
				int nk=ask1(l,r,n);
				a[l]=nw;
				int cp=nw+1;
				for (int i=l;i<=r;i++) {
					if (cp==nk) break;
					if (a[i]==-1) {
						a[i]=cp;
						cp++;
					}
				}
				nw=nk;
			} else {
				for (;;) {
					if (check(l,r,nw+1,n)) break;
					r++;
				}
				int nk=ask1(l,r,n);
				a[r]=nw;
				int cp=nw+1;
				for (int i=l;i<=r;i++) {
					if (cp==nk) break;
					if (a[i]==-1) {
						a[i]=cp;
						cp++;
					}
				}
				nw=nk;
			}
		}
		vector<int> ans;
		for (int i=0;i<n;i++) ans.push_back(a[i]);
		return ans;
	} else {
		mp.clear();
		int zeroid=find0(n);
		a[zeroid]=0;
		int l=zeroid;
		int r=zeroid;
		int nw=1;
		set<int> st;
		for (int i=0;i<n;i++)
			if (i!=zeroid)
				st.insert(i);
		for (;l>0||r<n-1;) {
			if (check(0,r,nw+1,n)) {
				for (;;) {
					if (check(l,r,nw+1,n)) break;
					l--;
				}
				int nk=ask1(l,r,n);
				a[l]=nw;
				st.erase(l);
				int cp=nw+1;
				auto v=st.lower_bound(l);
				for (;;) {
					if (cp==nk) break;
					int kk=*v;
					a[kk]=cp;
					cp++;
					auto ccc=v;
					ccc++;
					st.erase(v);
					v=ccc;
				}
				nw=nk;
			} else {
				for (;;) {
					if (check(l,r,nw+1,n)) break;
					r++;
				}
				int nk=ask1(l,r,n);
				a[r]=nw;
				st.erase(r);
				int cp=nw+1;
				auto v=st.lower_bound(l);
				for (;;) {
					if (cp==nk) break;
					int kk=*v;
					a[kk]=cp;
					cp++;
					auto ccc=v;
					ccc++;
					st.erase(v);
					v=ccc;
				}
				nw=nk;
			}
		}
		vector<int> ans;
		for (int i=0;i<n;i++) ans.push_back(a[i]);
		return ans;
	}
}
