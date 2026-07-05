#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

const int N=3e4+5;

void init(int c,int t) {return;}

bool used[N];
int temp[N];
set<int> s;
vector<int> res;

vector<int> perm(int n) {
	s.clear();
	res.clear();res.resize(n);
	int pos=0;
	for(int i=1;i<n;i++) s.insert(i);
	memset(used,0,sizeof(used));
	for(int i=1;i<n;i++) {
		int x=query(i,n-1);
		temp[i-1]=x;
		if(x==0) {
			used[0]=1;res[i-1]=0;
			pos=i-1;
			break;
		}if(i==1) {
			s.erase(x);
			used[x]=1;res[i-1]=x;
		}else if(temp[i-1]!=temp[i-2]) {
			s.erase(x);
			used[x]=1;res[i-1]=x;
		}
	}
	for(int i=n-1;i>=pos+1;i--) {
		int x=query(0,i-1);temp[i]=x;
		if(temp[i]!=temp[i+1]) {
			s.erase(x);
			used[x]=1;res[i]=x;
		}
	}int cnt=0,last=0;
	for(int i=0;i<pos;i++) {
		if(res[i])	{last=res[i];cnt=0;continue;}
		auto x=s.upper_bound(last);
		used[*x]=1;last=*x;s.erase(x);res[i]=last;
	}cnt=0;
	for(int i=n-1;i>=pos+1;i--) {
		if(res[i]) {last=res[i];cnt=0;continue;}
		auto x=s.upper_bound(last);
		used[*x]=1;last=*x;s.erase(x);res[i]=last;
	}
	return res;
}
