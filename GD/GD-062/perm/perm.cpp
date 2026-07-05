#include "perm.h"
#include <bits/stdc++.h>
#define maxn 30005
using namespace std;
int val[maxn];
set<int>odt,per;
int ql,qr;
/*int query(int l,int r){
	return 1;
}*/
void init(int c, int t){
    return;
}
void check1(int l,int r,int pl,int pr,int m){
	//cout<<l<<" "<<r<<" "<<pl<<" "<<pr<<"\n";
	if(pl==pr){
		val[pl]=l;ql=min(ql,pl);
		odt.erase(odt.lower_bound(pl));
		per.erase(per.lower_bound(l));
		while(!per.empty()){
			auto j=per.lower_bound(0);
			if(*j>r) break;
    		auto p=odt.lower_bound(ql);
    		val[*p]=*j;
    		odt.erase(p);
    		per.erase(j);
		}
		return;
	}
	int mid=pl+pr+1>>1,ans=query(mid,m);
	if(l<ans)  check1(l,ans-1,mid,pr,m);
    if(ans<=r) check1(ans,r,pl,mid-1,m);
    
}
void check2(int l,int r,int pl,int pr,int m){
	if(pl==pr){
		val[pl]=l;qr=max(qr,pl);
		odt.erase(odt.lower_bound(pl));
		per.erase(per.lower_bound(l));
		while(!per.empty()){
			auto j=per.lower_bound(0);
			if(*j>r) break;
    		auto p=odt.lower_bound(ql);
    		val[*p]=*j;
    		odt.erase(p);
    		per.erase(j);
		}
		return;
	}
	int mid=pl+pr>>1,ans=query(m,mid);
	if(l<ans)  check2(l,ans-1,pl,mid,m);
    if(ans<=r) check2(ans,r,mid+1,pr,m);
}
std::vector<int> perm(int n) {
	vector<int>ans;
	//odt.insert(-1);odt.insert(n);
	for(int i=0;i<=n-1;i++) odt.insert(i),per.insert(i);
    ql=0,qr=n-1;
    while(ql<qr){
    	int mid=ql+qr>>1;
    	if(query(0,mid)) qr=mid;
    	else ql=mid+1;
	}
	val[ql]=0;
	odt.erase(odt.lower_bound(ql));
	per.erase(0);
	while(!per.empty()){
		//cout<<ql<<" "<<qr<<" "<<*per.lower_bound(0)<<"\n";
    	int o1=query(0,qr);
    	int o2=query(ql,n-1);
    	int m=max(o1,o2);
    	int k=min(o1,o2);
		//cout<<"pos "<<o1<<" "<<o2<<"\n";
		while(!per.empty()){
			auto j=per.lower_bound(0);
			if(*j>k-1) break;
    		auto p=odt.lower_bound(ql);
    		val[*p]=*j;
    		odt.erase(p);
    		per.erase(j);
		}
		k=*per.lower_bound(0);
		if(o1!=o2){
			if(o1>o2) check1(k,m-1,0,ql-1,qr);
			else check2(k,m-1,qr+1,n-1,ql);
		}
		while(!per.empty()){
			auto j=per.lower_bound(0);
			if(*j>m-1) break;
    		auto p=odt.lower_bound(ql);
    		val[*p]=*j;
    		odt.erase(p);
    		per.erase(j);
		}
	}
	for(int i=0;i<=n-1;i++) ans.push_back(val[i]);
    return ans;
}
/*int main(){
	
}*/
