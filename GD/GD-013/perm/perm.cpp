#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
int qry(int l,int r,int n){
	if(!l&&r==n-1) return n;
	return query(l,r);
}
std::vector<int> perm(int n) {
    std::vector<int> a(n+1),b(n+1),l(n+1),r(n+1),p(n);
    for(int i=0;i<n;i++) l[i]=0,r[i]=n-1;
    int ps=n-1;
    for(int i=0;i<n;i++){
    	int res=qry(i,n-1,n);
    	if(!res){
    		ps=i-1;
    		break;
		}
		a[i]=res;
	}
	for(int i=ps;i<n;i++) b[i]=qry(0,i,n);
	l[0]=r[0]=ps;
	for(int i=ps;i<n;i++)
		if(i&&b[i]!=b[i-1]){
			l[b[i-1]]=r[b[i-1]]=i;
			for(int j=b[i-1]+1;j<b[i];j++)
				r[j]=std::min(r[j],i-1);
			l[b[i]]=std::max(l[b[i]],i+1);
		}
	for(int i=0;i<=ps;i++)
		if(a[i]!=a[i+1]){
			l[a[i+1]]=r[a[i+1]]=i;
			for(int j=a[i+1]+1;j<a[i];j++)
				l[j]=std::max(l[j],i+1);
			r[a[i]]=std::min(r[a[i]],i-1);
		}
//	for(int i=0;i<n;i++) assert(l[i]<=r[i]);
	std::vector<int> vc[n];
	for(int i=0;i<n;i++)
		vc[l[i]].push_back(i);
	std::priority_queue<std::pair<int,int>> q;
	for(int i=0;i<n;i++){
		for(int x:vc[i]) 
			q.push(std::make_pair(-r[x],x));
		p[i]=q.top().second,q.pop();
	}
	return p;
}
