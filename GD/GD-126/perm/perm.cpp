#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+5;
int a[N];
deque<pair<int,int>> l,r;
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	memset(a,-1,sizeof(a));
	int las=n,m=0;
	for(int i=n-2;i>=0;i--){
		int w=query(0,i);
		if(w==0){
			a[i+1]=0;
			m=i+1;
			break;
		}
		if(w!=las){
			a[i+1]=w;
			r.push_front({i+1,w});
			las=w;
		}
	}
	if(m==0){
		a[0]=0;
	}
	las=n;
	for(int i=1;i<=m;i++){
		int w=query(i,n-1);
		if(w!=las){
			las=w;
			a[i-1]=w;
			l.push_back({i-1,w});
		}
	}
/*	for(auto [pos,val]:l){
		cerr<<pos<<" "<<val<<"\n";
	}
	cerr<<m<<"\n"; 
	for(auto [pos,val]:r){
		cerr<<pos<<" "<<val<<"\n";
	}*/
	int lp=m,rp=m;
	las=0;
	vector<int> emp;
	while(rp-lp+1!=n){
		int pos,val;
		auto lcas=[&](){
			tie(pos,val)=l.back();
			l.pop_back();
			for(int i=las+1;i<val;i++){
				int u=emp.back();
				emp.pop_back();
				a[u]=i;
			}
			las=val;
			for(int i=pos+1;i<=lp-1;i++){
				emp.push_back(i);
			}
			lp=pos;
		};
		auto rcas=[&](){
			tie(pos,val)=r.front();
			r.pop_front();
			for(int i=las+1;i<val;i++){
				int u=emp.back();
				emp.pop_back();
				a[u]=i;
			}
			las=val;
			for(int i=rp+1;i<=pos-1;i++){
				emp.push_back(i);
			}
			rp=pos;
		};
		if(l.empty()){
			rcas();
		}
		else if(r.empty()){
			lcas();
		}
		else if(l.back().second<r.front().second){
			lcas();
		}
		else{
			rcas();
		}
	}
	for(int i=las+1;i<n;i++){
		int u=emp.back();
		emp.pop_back();
		a[u]=i;
	}
	vector<int> ans;
	for(int i=0;i<n;i++){
		ans.push_back(a[i]);
	}
	return ans;
}
