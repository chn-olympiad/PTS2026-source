#include<bits/stdc++.h>
#include "perm.h"

using namespace std;
namespace grader {
	int n,m;
	vector<int> p;
	int ask(vector<int> &w) {
		vector<int> s(n);
		for(auto x: w) s[x]=1;
		for(int i=0;i<n;++i) if(!s[i]) return i;
		return n;
	}
	int query(int l,int r) {
		if(l<0 or r>n-1 or l>r) {
			cout<<"Invalid operation."<<endl;
			exit(0);
		}
		++m;
		return ask(vector<int>(p.begin()+l,p.begin()+r+1));
	}
}
int query(int l,int r) {
	return grader::query(l,r);
}

int c,t,m;

int main() {
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
	cin>>c>>t;
	for(int tt=1;tt<=t;++tt) {
		int n;
		cin>>n;
		vector<int> p(n);
		for(int i=0;i<n;++i) cin>>p[i];
		grader::n=n;
		grader::m=0;
		grader::p=p;
		auto q=perm(n);
		cout<<"Wrong answer."<<endl;
		return 0;
	}
}
