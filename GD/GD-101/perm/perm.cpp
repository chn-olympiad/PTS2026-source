#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}
int n;
vector<int> p;
set<int> s;
int a1[30007],a2[30007];
vector<int> perm(int N) {
	n=N;
	//cerr<<n<<endl;
	p.clear();
	p.resize(n);
	s.clear();
	for(int i=0;i<n;i++) a1[i]=a2[i]=0;
	a1[n-1]=a2[0]=n;
	int ans=0;
	for(int i=n-2;i>=0;i--){
		a1[i]=query(0,i);
		if(a1[i]==0){
			ans=i+1;
			break;
		}
	}
	for(int i=1;i<=ans;i++) a2[i]=query(i,n-1);
	for(int i=0;i<n;i++) if(i!=ans) s.insert(i);
	p[ans]=0;
	int L=ans,R=ans;
	for(int i=1;i<n;i++){
		int a=a1[R],b=a2[L],t=0;
		if(a!=i&&b!=i){
			t=*s.lower_bound(L);
			assert(t<R);
		}
		if(a==i){
			t=R+1;
			while(a1[t]==i) t++;
			R=t;
		}
		if(b==i){
			t=L-1;
			while(a2[t]==i) t--;
			L=t;
		}
		s.erase(t);
		p[t]=i;
	}
    return p;
}
