#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}
int a[30100],b[30100];
vector<int> v,vv,tv;
vector<int> perm(int n) {
	a[n-1]=0;
	b[0]=0;
	int ll,rr;
	for(int i=0;i<n-1;++i){
		// cout<<i+1<<" "<<n-1<<endl;
		a[i]=query(i+1,n-1);
		// cout<<a[i]<<" ";
		if(!a[i]){
			ll=i-1;
			rr=i+1;
			break;
		}
	}
	// cout<<endl;
	for(int i=n-1;i>=rr;--i){
		// cout<<0<<" "<<i-1<<endl;
		b[i]=query(0,i-1);
		// cout<<b[i]<<" ";
	}
	// cout<<endl;
	v.clear();
	vv.clear();
	tv.clear();
	v.resize(n,-1);
	v[ll+1]=0;
	// for(int i=0;i<n;++i){
	// 	if(!a[i]){
	// 		// cout<<i<<endl;
	// 		ll=i-1;
	// 		rr=i+1;
	// 		v[i]=0;
	// 		break;
	// 	}
	// }
	int cur=1;
	for(;ll>=0||rr<n;){
		int j,bb=0;
		if(ll<0){
			j=b[rr];
			bb=1;
		}else if(rr>=n){
			j=a[ll];
		}else if(a[ll]<b[rr]){
			j=a[ll];
		}else{
			j=b[rr];
			bb=1;
		}
		// cout<<ll<<" "<<rr<<"  "<<cur<<"  "<<j<<" "<<bb<<endl;
		if(bb){
			for(;rr<n-1&&b[rr+1]==j;++rr){
				tv.emplace_back(rr);
			}
			v[rr]=j;
			++rr;
		}else{
			for(;ll>0&&a[ll-1]==j;--ll){
				tv.emplace_back(ll);
			}
			v[ll]=j;
			--ll;
		}
		for(;cur<j;++cur){
			vv.emplace_back(cur);
		}
		cur=j+1;
	}
	for(;cur<n;++cur){
		vv.emplace_back(cur);
	}
	for(int i=0;i<vv.size();++i){
		v[tv[i]]=vv[i];
	}
	// for(int i=0;i<n;++i){
	// 	cout<<v[i]<<" ";
	// }
	// cout<<endl;
	return v;
}