#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
#define dbg(x) cerr<<#x":"<<(x)<<' '
#define dbe(x) cerr<<#x":"<<(x)<<endl
#define eb emplace_back
#define ep emplace
#define endl '\n'
using ll=long long;
using vi=vector<int>;
using vl=vector<ll>;
using tp=tuple<int,int>;

int C=0,T=0;
void init(int c,int t){
	C=c,T=t;
}

vi perm(int n){
	using ull=unsigned long long;
	unordered_map<ull,int>mp;
	auto hspr=[&](int l,int r){return ((ull)l<<32)|r;};
	auto ask=[&](int l,int r){
		//dbg(l),dbg(r),dbe(query(l,r));
		if(mp.count(hspr(l,r)))return mp[hspr(l,r)];
		return mp[hspr(l,r)]=query(l,r);
	};
	int l=0,r=n-1,mid;
	if(9<=C&&C<=10){
		l=r=0;
	}else{
		while(l<r){
			mid=(l+r)/2;
			if(ask(l,mid)==0)l=mid+1;
			else r=mid;
		}
	}
	vi a(n,-1);
	a[l]=0;
	int p=1;
	if(11<=C&&C<=12){
		for(int p=1;p<n;p++){
			if(l>0&&ask(l-1,r)==p+1)a[--l]=p;
			else a[++r]=p;
		}
		return a;
	}
	deque<int>dq;
	while(p<n){
		//dbg(l),dbg(r),dbe(p);
		if(l>0&&ask(0,r)>p){
			int el=0,er=l-1,mid,sc=-1;
			while(el<=er){
				mid=(el+er)/2;
				if(ask(mid,r)>p)el=mid+1,sc=mid;
				else er=mid-1;
			}
			//dbe(sc);
			//if(sc==-1)return cerr<<"hyw1\n",{-1};
			for(int i=l-1;i>=sc;i--){
				//a[i]=p++;
				dq.emplace_front(i);
			}
			int o=ask(sc,r);
			while(p<o){
				a[dq.front()]=p++;
				dq.pop_front();
			}
			l=sc;
		}else if(r<n-1){
			int el=r+1,er=n-1,mid,sc=-1;
			while(el<=er){
				mid=(el+er)/2;
				if(ask(l,mid)>p)er=mid-1,sc=mid;
				else el=mid+1;
			}
			//dbe(sc);
			//if(sc==-1)return cerr<<"hyw2\n",{-1};
			for(int i=r+1;i<=sc;i++){
				//a[i]=p++;
				dq.eb(i);
			}
			int o=ask(l,sc);
			while(p<o){
				a[dq.back()]=p++;
				dq.pop_back();
			}
			r=sc;
		}else{
			break;
		}
		//for(auto v:a)cerr<<v<<' ';
		//cerr<<endl;
	}
	//for(auto v:a)cerr<<v<<' ';
	//cerr<<endl;
	return a;
}