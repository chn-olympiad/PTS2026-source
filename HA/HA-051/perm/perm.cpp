#include "perm.h"
#include<bits/stdc++.h>
int C;
const int N=3e4+100;
int a[N];
void init(int c, int t) {C=c;return;}
void SubB(int n) {
	int l=1,r=n;
	a[1]=query(1,n-1);
	a[n]=query(0,n-2);
	if(a[1]==0) {
		for(int k=1;k<a[n];k++) a[k+1]=k;
		for(int j=a[n]+1;j<n;j++) a[j]=j;
	}
	else {
		for(int k=1;k<a[0];k++) a[n-k]=k;
		for(int j=a[n]+1;j<n;j++) a[n-j+1]=j;
	}
}
void SubA(int n) {
	std::set<int>s;
	s.clear();
	for(int i=1;i<n;i++) s.insert(i);
	a[1]=0;
	int lst=n;
	for(int i=n-1;i>=2;i--) {
		int w=query(0,i-1);
		if(lst==w) {a[i+1]=*s.rbegin();s.erase(s.find(a[i+1]));}
		else {a[i+1]=w;s.erase(s.find(w));lst=w;}
	}
	a[2]=*s.begin();
} 
std::vector<int> perm(int n) {
	if(C==11||C==12) {
		SubB(n);
		std::vector<int>o;
		for(int i=1;i<=n;i++) {o.push_back(a[i]);}
		return o;
	}
	if(C==9||C==10) {
		SubA(n);
		std::vector<int>o;
		for(int i=1;i<=n;i++) {o.push_back(a[i]);}
		return o;
	}
	std::set<int>s;
	for(int i=0;i<n;i++) {a[i+1]=-1;s.insert(i+1);}
	a[1]=query(1,n-1);
	a[n]=query(0,n-2);
	s.erase(s.find(1));
	s.erase(s.find(n));
	int k=1;
	if(a[1]==0) k=1;
	else if(a[n]==0) k=n;
	else {
		for(int j=20;j>=0;j--) {
			if(k+(1<<j)-1>n-1) continue;
			int x=query(0,k+(1<<j)-1);
			if(x==0) {
				k+=(1<<j);
			}
		}
		k++;
		a[k]=0;
		s.erase(k);
	}
	int L=k,R=k;
	int w=1;
	for(int i=1;i<n;i++) {
		if(a[1]==i) {L=1;w=query(L-1,R-1);continue;}
		if(a[n]==i) {R=n;w=query(L-1,R-1);continue;}
		if(w!=i) {//如果在里面，你是没有办法确认这个位置的，直接随便选一个就行
			int x=*s.lower_bound(L);
			s.erase(s.find(x));
			a[x]=i;
			continue;
		}
		bool flag=0; 
		int X=w;
		if(L!=1) X=query(0,R-1);//看看是不是在右边
		if(X>i) {
			for(int j=20;j>=0;j--) {
				if(L-(1<<j)-1<0) continue;
				w=query(L-(1<<j)-1,R-1);
				if(w==i) {
					L-=(1<<j);
				}
			}
			--L;
			a[L]=i;
			s.erase(s.find(L));
			w=query(L-1,R-1);
			// for(int j=L-1;j>=1;j--) {
			// 	w=query(j-1,R-1);
			// 	if(w>i) {
			// 		L=j;
			// 		a[j]=i;
			// 		s.erase(s.find(j));
			// 		break;
			// 	}
			// }
		}
		else {
			for(int j=20;j>=0;j--) {
				if((1<<j)+R-1>=n) continue;
				w=query(L-1,R+(1<<j)-1);
				if(w==i) {
					R+=(1<<j);
				}
			}
			R++;
			a[R]=i;
			s.erase(s.find(R));
			w=query(L-1,R-1);
			// for(int j=R+1;j<=n;j++) {
				// w=query(L-1,j-1);
				// if(w>i) {
					// R=j;
					// a[j]=i;
					// s.erase(s.find(j));
					// break;
				// }
			// }
		}
	}
	std::vector<int>o;
	for(int i=1;i<=n;i++) {
		o.push_back(a[i]);
	}
	return o;
}