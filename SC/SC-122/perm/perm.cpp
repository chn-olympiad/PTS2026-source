#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
vector<int>p,R;
int N[]={6,10,10,10,100,100,100,100,100,30000,30000,30000,30000,
30000,30000,30000,30000,30000,30000,30000,30000},n;
int f[100010],b[100010];
set<int>s;
void init(int c,int t){
	
}
vector<int> perm(int n){
	::n=n;
	p.resize(n),R.resize(n),s.clear(); 
	for(int i=0;i<n;i++) p[i]=0,R[i]=0,s.insert(i);
	int pos0=n-1;
	b[0]=n;
	for(int i=1;i<n;i++){
		b[i]=query(i,n-1);
		if(b[i]==0){
			pos0=i-1;
			break;
		}
	}
	f[n-1]=n;
	for(int i=n-2;i>=pos0;i--) f[i]=query(0,i);
	R[pos0]=1;
	s.erase(0);
	for(int i=pos0-1;i>=0;i--) if(b[i]!=b[i+1]) p[i]=b[i+1],R[i]=1,s.erase(p[i]);
	for(int i=pos0+1;i<n;i++) if(f[i]!=f[i-1]) p[i]=f[i-1],R[i]=1,s.erase(p[i]);
	if(pos0<n/2){
		for(int i=pos0+1;i<n;i++){
			if(R[i]) continue;
			int t=*s.begin();
			if(t==f[i]) t=*next(s.begin());
			p[i]=t,R[i]=1,s.erase(t);
		}
		for(int i=pos0-1;i>=0;i--){//ok[1,b[i]-1] , no[b[i]]
			if(R[i]) continue;
			int t=*s.begin();
			if(t==b[i]) t=*next(s.begin());
			p[i]=t,R[i]=1,s.erase(t);
		}
	}
	else{
		for(int i=pos0-1;i>=0;i--){//ok[1,b[i]-1] , no[b[i]]
			if(R[i]) continue;
			int t=*s.begin();
			if(t==b[i]) t=*next(s.begin());
			p[i]=t,R[i]=1,s.erase(t);
		}
		for(int i=pos0+1;i<n;i++){
			if(R[i]) continue;
			int t=*s.begin();
			if(t==f[i]) t=*next(s.begin());
			p[i]=t,R[i]=1,s.erase(t);
		}
	}
//	cout<<p.size()<<"\n";
//	for(int i=0;i<p.size();i++) cout<<p[i]<<" ";
//	cout<<"\n";
	return p;
}
//LBY NB!!! 