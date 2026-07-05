#include "perm.h"

using namespace std;

const int N=31023;

void init(int c,int t){}

int f0(int l,int r){
	if(l==r) return l;
	int m=l+r>>1,x=query(l,m);
	return x?f0(l,m):f0(m+1,r);
}

int a[N],u[N],c;vector<int> ans;

vector<int> perm(int n){
	int P=f0(0,n-1),L=P,R=P,la=1;
	ans.clear();a[P]=0;
	while(L||R<n-1){int x;
		if(query(0,R)!=la){
			while((x=query(--L,R))==la) u[++c]=L;
			a[L]=la;
		}else{
			while((x=query(L,++R))==la) u[++c]=R;
			a[R]=la;
		}
		for(int i=la+1;i<x;++i) a[u[c--]]=i;
		la=x;
	}
	for(int i=0;i<n;++i) ans.push_back(a[i]);
	return ans;
}
