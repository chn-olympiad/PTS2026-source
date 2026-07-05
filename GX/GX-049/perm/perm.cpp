#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
const int inf=1e9;
int a[30005],b[30005],ly,yl[30005],tr[120005];
struct line{
	int l,r,id;
}p[30005];
bool cmp(line x,line y){
	return (x.r-x.l+1)<(y.r-y.l+1);
}
int ls(int p){return p<<1;}
int rs(int p){return p<<1|1;}
void push_up(int p){
	tr[p]=min(tr[ls(p)],tr[rs(p)]);
	return;
}
void build(int p,int l,int r){
	if(l==r){
		tr[p]=l;
		return;
	}
	int mid=(l+r)>>1;
	build(ls(p),l,mid);
	build(rs(p),mid+1,r);
	push_up(p);
	return;
}
void update(int p,int l,int r,int nn){
	if(l==nn&&nn==r){
		tr[p]=inf;
		return;
	}
	int mid=(l+r)>>1;
	if(nn<=mid)update(ls(p),l,mid,nn);
	else update(rs(p),mid+1,r,nn);
	push_up(p);
	return;
}
int quer(int p,int l,int r,int nl,int nr){
	if(nl<=l&&r<=nr)return tr[p];
	int res=inf,mid=(l+r)>>1;
	if(nl<=mid)res=min(res,quer(ls(p),l,mid,nl,nr));
	if(nr>mid)res=min(res,quer(rs(p),mid+1,r,nl,nr));
	return res;
}
vector<int> perm(int n){
	vector<int> ans;
	ans.clear();
	for(int i=0;i<=n+1;i++)a[i]=0,b[i]=0,yl[i]=0;
	for(int i=0;i<n;i++)p[i].l=1,p[i].r=n,p[i].id=i;
	build(1,1,n);
	a[n]=n;
	b[1]=n;
	ly=0;
	for(int i=n-1;i>=1;i--){
		a[i]=query(0,i-1);
		if(!a[i]){
			ly=i;
			break;
		}
	}
	for(int i=ly+1;i>=2;i--)b[i]=query(i-1,n-1);
	for(int i=1;i<=n;i++){
		if(a[i]!=a[i-1]){
			p[a[i-1]].l=max(i,p[a[i-1]].l);
			p[a[i-1]].r=min(i,p[a[i-1]].r);
			for(int j=a[i-1]+1;j<a[i];j++)p[j].r=min(i,p[j].r);
		}
	}
	for(int i=n;i>=1;i--){
		if(b[i]!=b[i+1]){
			p[b[i+1]].l=max(i,p[b[i+1]].l);
			p[b[i+1]].r=min(i,p[b[i+1]].r);
			for(int j=b[i+1]+1;j<b[i];j++)p[j].l=max(i,p[j].l);
		}
	}
	sort(p+0,p+n,cmp);
	for(int i=0;i<n;i++){
		int wz=quer(1,1,n,p[i].l,p[i].r);
		yl[wz]=p[i].id;
		update(1,1,n,wz);
	}
	for(int i=1;i<=n;i++)ans.push_back(yl[i]);
	return ans;
}
