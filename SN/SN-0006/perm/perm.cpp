#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+5;
int a[N],p[N],l[N],r[N];
void init(int c, int t) {
    return;
}
int q(int l,int r){
	return query(l-1,r-1);
}
std::vector<int> perm(int n) {
	memset(a,0,sizeof(a));
	memset(p,0,sizeof(p));
	memset(l,0,sizeof(l));
	memset(r,0,sizeof(r));
	int lst=n;
	int cnt=0;
	for(int i=n-1;i>=1;i--){
		int x=q(1,i);
		if(x!=lst){
			a[x]=i+1;
			for(int j=lst-1;j>x;j--) cnt++,r[j]=i;
		}
		if(x==0) break;
		lst=x;
	}
	lst=n;
	for(int i=2;i<=a[0]+1;i++){
		int x=0;
		if(i==a[0]+1) x=0;
		else x=q(i,n);
//		cout<<x<<' ';
		if(x!=lst){
			a[x]=i-1;
			for(int j=lst-1;j>x;j--) cnt++,l[j]=i;
		}
		if(x==0) break;
		lst=x;
	}
	set<int> s;
	for(int i=1;i<=n;i++) s.insert(i);
	for(int i=0;i<n;i++) if(a[i]) s.erase(a[i]);
	for(int i=0;i<n;i++){
		if(!a[i]){
			int pos=*s.lower_bound(l[i]);
			a[i]=pos;
			s.erase(pos);
		}/*else{
//			cout<<i<<' '<<a[i]<<'\n';
		}*/
	}
	for(int i=0;i<n;i++) p[a[i]-1]=i;
	vector<int> ans;
	for(int i=0;i<n;i++) ans.push_back(p[i]);
//	cout<<cnt<<'\n';
	return ans;
}
//1h25min 100pts
