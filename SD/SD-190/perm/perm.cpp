#include<bits/stdc++.h>
#include "perm.h"
#define int long long
#define rep(i,a,n) for(int i=a; i<=n; i++)
#define dop(i,a,n) for(int i=n; i>=a; i--) 
#define fast cin.tie(0),cout.tie(0),ios::sync_with_stdio(0)
#define fre(k) freopen(k".in","r",stdin),freopen(k".out","w",stdout)
using namespace std;
const int N=3e4+10;
int p,k,lk,lst,v,t[N],l,r,d;
map<pair<int,int>,int> mp;
void init(int c,int t){p=c;return;}
vector<int> perm(int n){
	vector<int> a(n);v=2;
	rep(i,0,n) t[i]=0;
	mp.clear();
	if(p<=10&&p>=9){
		a[0]=0;k=1,lst=1;
		rep(i,1,n-1){
			lk=k;k=query(0,i);
			if(lk!=k) a[i]=lk,t[lk]=1;
		}
		rep(i,1,n-1){
			while(t[v]) v++;
			if(!a[i]) a[i]=v,t[v]=1;
		}
	}else if(p<=12&&p>=11){
		r=n-1;l=d=0,v=1;
		while(l<=r){
			int mid=(l+r)>>1;
			if(query(l,mid)) r=mid-1;
			else l=mid+1;
		}
		r=l;
		rep(i,0,n-1){
			if(l<1&&r>=n-1) break;
			if(d==1&&r<n-1||l<1){
				k=query(l,r+1);
				if(k==v) d=0,a[--l]=k,v=k+1;
				else a[++r]=k-1,v=k;
			}else{
				k=query(l-1,r);
				if(k==v) d=1,a[++r]=k,v=k+1;
				else a[--l]=k-1,v=k;
			}
		}
	}else{
		int fl,fr;
		l=0,r=n-1;k=0,v=1;
		while(l<=r){
			int mid=(l+r)>>1;
			mp[{l,mid}]=(mp[{l,mid}]?mp[{l,mid}]:query(l,mid));
			if(mp[{l,mid}]) r=mid-1;
			else l=mid+1;
		}
		fl=fr=k=l;
		a[l]=0;
		rep(i,1,n-1){
			l=0,r=fl-1;int flg=0;
			if(fl<=0&&fr>=n-1||fr>n-1||fl<0) break;
			while(l<r){
				int mid=(l+r)>>1;
				mp[{mid,fr}]=(mp[{mid,fr}]?mp[{mid,fr}]:query(mid,fr));
				if(mp[{mid,fr}]<i+1) r=mid-1;
				else l=mid+1;
			}
			mp[{l,fr}]=(mp[{l,fr}]?mp[{l,fr}]:query(l,fr));
			if(mp[{l,fr}]>=i+1){a[l]=i;t[i]=1;fl=l;continue;}
			l=fr+1,r=n-1;
			while(l<=r){
				int mid=(l+r)>>1;
				mp[{fl,mid}]=(mp[{fl,mid}]?mp[{fl,mid}]:query(fl,mid));
				if(mp[{fl,mid}]<i+1) l=mid+1;
				else r=mid-1;
			}
			a[l]=i;fr=l;t[i]=1;
		}
		rep(i,0,n-1){
			while(t[v]) v++;
			if(!a[i]&&i!=k) a[i]=v,t[v]=1;
		}
	}
	return a;
}
