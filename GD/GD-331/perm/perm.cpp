#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int MAXN=3e4+10;
int fw,b[MAXN],f[MAXN];
void init(int c, int t){
	fw=c;
    return;
}
vector<int> perm(int n){
//    query(0, 3);
//    query(3, 4);
//    query(1, 5);
//    query(3, 5);
//    return std::vector<int>{4, 2, 5, 3, 0, 1};
	if(n==1) return vector<int>{0};
	vector<int> A(n);
	int cnt=0,id=0;
	for(int i=0;i<n;i++) b[i]=0;
	A[0]=query(1,n-1);
	A[n-1]=query(0,n-2);
	int l=0,r=n-1,L=1,R=n-2;
	while(L<r&&l<R){
		int w=0;
		if(A[l]>A[r]){
			w=query(L+1,r);
			if(w!=A[l]) l=L,A[l]=w;
			else A[L]=--id;
			++L;
		}else{
			w=query(l,R-1);
			if(w!=A[r]) r=R,A[r]=w;
			else A[R]=--id;
			--R;
		}
	}
	for(int i=0;i<n;i++) if(A[i]!=-1) b[A[i]]=1;
	for(int i=0;i<n;i++) if(!b[i]) f[++cnt]=i;
	sort(f+1,f+1+cnt);
	for(int i=0;i<n;i++) if(A[i]<0) A[i]=f[cnt+A[i]+1];
//	for(int i=0;i<n;i++) cout<<A[i]<<" ";
//	cout<<endl; 
	return A;
}
