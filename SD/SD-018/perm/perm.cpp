// D2T1
// exp. 100 / O(n log n) , n querys
#include "perm.h"
#include<iostream>
#include<cstdio>
#include<cstdlib>
#include<cmath>
#include<ctime>
#include<cctype>
#include<cstring>
#include<fstream>
#include<random>
#include<map>
#include<set>
#include<vector>
#include<algorithm>
#include<queue>
#include<string>
#define ll int
#define ull unsigned long long
#define lf double
#define ld long double
using namespace std;
ll C,T;
vector<ll> ans,rev; 
set<ll> pos;
void init(int c, int t) {
	C=c;T=t;
}
void test(){
	for(int i=0;i<ans.size();i++){
		cout<<ans[i]<<' ';
	}
	cout<<endl;
}
vector<int> perm(int n) {
	ll p=n-1,lst=n;
	ans.clear();
	rev.clear();
	pos.clear();
	for(int i=0;i<n;i++){
		ans.push_back(-1);
		rev.push_back(-1);
		pos.insert(i);
	}
	while(p--){
		ll now=query(0,p);
		if(now!=lst){
			pos.erase(pos.find(p+1));
			ans[p+1]=now;
			rev[now]=p+1;
			if(now==0){
				break;
			}
			else{
				lst=now;
			}
		}
	}
	ll P=p+1;
	p=1;lst=n;
	while(p<=P){
		ll now=query(p,n-1);
//		cout<<p<<' '<<n-1<<' '<<now<<' '<<lst<<endl;
		if(now!=lst){
			pos.erase(pos.find(p-1));
			ans[p-1]=now;
			rev[now]=p-1;
			lst=now;
		}
		p++;
	}
	lst=0;
	for(int i=1;i<n;i++){
		if(rev[i]!=-1){
			for(int j=lst+1;j<i;j++){
				set<ll>::iterator it=pos.upper_bound(P);
				it--;
				ans[(*it)]=j;
				rev[j]=(*it);
				pos.erase(it);
			}
			lst=i;
			P=max(P,rev[i]);
		}
	}
	for(int i=0;i<n;i++){
		if(rev[i]==-1){
			ans[(*pos.begin())]=i;
			pos.erase(pos.begin());
		}
	}
	return ans;
}
//g++ grader.cpp perm.cpp -o perm -std=gnu++14
