#include "perm.h"
#include <bits/stdc++.h>

//#define int long long
//#define ll long long
//#define pii pair<int,int>
//#define fi first
//#define se second
#define pb emplace_back
//#define piii pair<int,pair<int,int>>

using namespace std;

const int N=30010,mod=998244353;

int pr[N],su[N],l[N],r[N],ans[N];

void init(int c, int t){
	return ; 
}

std::vector<int> perm(int n){
	memset(pr,0,sizeof pr);
	memset(su,0,sizeof su);
	memset(l,0,sizeof l);
	memset(r,0,sizeof r);
	int ooo=0;
	for(int i=n-1;i>=1;i--){
		pr[i]=query(0,i-1);
		if(pr[i]==0){
			ooo=i;
			break;
		}
	}//ooo 是 0的位置 
	pr[n]=su[n]=n;
	for(int i=n-1;i>=1;i--){
		su[i]=query(n-i,n-1);
		if(n-i==ooo)break;
	}
	int id=1;
	for(int i=0;i<n;i++){
		while(pr[id]<=i)id++;
		r[i]=id-1;
	}
	id=1;
	for(int i=0;i<n;i++){
		while(su[id]<=i)id++;
		l[i]=(n-id);
	}
	set<int> s;s.clear();
	for(int i=0;i<n;i++){
		s.insert(i);
	}
	for(int i=0;i<n;i++){
		//知道了l[i],r[i]
//		int o=*(s.lower_bound(l[i]));
//		ans[o]=i; 
//		s.erase(s.find(o));
		if(l[i]==r[i]){
			ans[l[i]]=i;
			s.erase(s.find(l[i]));
		} 
		else if(l[i]<l[i-1]){
			ans[l[i]]=i;
			s.erase(s.find(l[i]));
		}
		else if(r[i]>r[i-1]){
			ans[r[i]]=i;
			s.erase(s.find(r[i]));
		}
		else{
			int o=*(s.lower_bound(l[i]));
			ans[o]=i; 
			s.erase(s.find(o));
		}
	}
	vector<int> v;
	for(int i=0;i<n;i++)
	v.pb(ans[i]);
	return v;
}
