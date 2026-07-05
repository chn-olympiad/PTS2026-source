#include "perm.h"
#include<iostream>
#include<algorithm>
#include<queue>
#include<array>
#include<map>
#include<set>
#define vec vector
#define pb push_back
#define arr array
#define rep(i,l,r) for(int i=(l),i##_=(r); i<=i##_; i++)
#define per(i,l,r) for(int i=(l),i##_=(r); i>=i##_; i--)
using namespace std;

int tid;
map<arr<int,2>,int> mp;

void init(int c,int t){
	tid=c;
}

int qry(int l,int r){
	if(mp.count({l,r})) return mp[{l,r}];
	return mp[{l,r}]=query(l,r);
	// return query(l,r);
}

namespace bf{
auto main(int n){
	int p=[&](){
		int l=0, r=n-1, res=-1;
		while(l<=r){
			int mid=(l+r)>>1;
			int t=qry(0,mid);
			if(t!=0) res=mid, r=mid-1; else l=mid+1;
		} return res;
	}(), q=p;
	vec<int> a(n,-1), ok(n);
	a[p]=0;
	ok[0]=1;
	// cout<<"pq "<<p<<' '<<q<<endl;

	set<int> ps;
	rep(i,0,n-1) ps.insert(i);
	ps.erase(p);

	int cur=1;
	while(p!=0 || q!=n-1){
		int t1=qry(0,q);
		int t2=qry(p,n-1);
		int lst=cur;
		// cout<<"hi "<<t1<<' '<<t2<<' '<<cur<<endl;
		if(t1!=cur){
			int i=[&](){
				int l=0, r=p-1, res=-1;
				while(l<=r){
					int mid=(l+r)>>1;
					int t=qry(mid,q);
					if(t!=cur) res=mid, l=mid+1; else r=mid-1;
				} return res;
			}();
			// cout<<"i "<<i<<endl;
			a[i]=cur;
			ok[cur]=1;
			p=i;
			cur=qry(p,q);
			ps.erase(i);
			goto OK;
		}
		if(t2!=cur){
			int i=[&](){
				int l=q+1, r=n-1, res=-1;
				while(l<=r){
					int mid=(l+r)>>1;
					int t=qry(p,mid);
					if(t!=cur) res=mid, r=mid-1; else l=mid+1;
				} return res;
			}();
			a[i]=cur;
			ok[cur]=1;
			q=i;
			cur=qry(p,q);
			ps.erase(i);
			goto OK;
		}
		OK:;
		int t=cur-1;
		for(auto it=ps.lower_bound(p); it!=ps.end() && *it<=q; it=ps.erase(it)){
			if(t>lst) a[*it]=t--;
			else break;
		}
		// rep(i,p,q) if(a[i]==-1 && t>lst) a[i]=t--;

		// cout<<"pq "<<p<<' '<<q<<endl;
		// rep(i,0,n-1) cout<<a[i]<<' ';cout<<endl;
	}
	return a;
}
}

namespace SA{
auto main(int n){
	int lst=0;
	vec<int> a(n,-1), ok(n);
	rep(i,0,n-1){
		int t=qry(0,i);
		// cout<<i<<' '<<t<<endl;
		if(t!=lst){
			a[i]=lst;
			ok[a[i]]=1;
			lst=t;
		}
	}
	deque<int> t;
	rep(i,0,n-1) if(!ok[i]) t.pb(i);
	rep(i,0,n-1) if(a[i]==-1) a[i]=t.front(), t.pop_front();
	// rep(i,0,n-1) cout<<a[i]<<" \n"[i==n-1];
	return a;
}
}

namespace SB{
auto main(int n){
	int p=[&](){
		int l=0, r=n-1, res=-1;
		while(l<=r){
			int mid=(l+r)>>1;
			int t=qry(0,mid);
			if(t!=0) res=mid, r=mid-1; else l=mid+1;
		} return res;
	}(), q=p;
	vec<int> a(n,-1), ok(n);
	a[p]=0;
	ok[0]=1;
	int cur=1;
	while(p>0 && q<n-1){
		int t=qry(p-1,q);
		if(t!=cur){
			a[--p]=cur;
			cur++;
		}else{
			a[++q]=cur;
			cur++;
		}
	}
	while(p>0) a[--p]=cur++;
	while(q<n-1) a[++q]=cur++;
	// rep(i,0,n-1) cout<<a[i]<<" \n"[i==n-1];
	return a;
}
}

vec<int> perm(int n){
	auto _=move(mp);

	if(n<=100)
		return bf::main(n);
	if(9<=tid && tid<=10)
		return SA::main(n);
	if(11<=tid && tid<=12)
		return SB::main(n);
	return bf::main(n);
}
