#include "perm.h"
using namespace std;
void init(int c,int t){}
vector<int>perm(int n){
	int pos[30005],p[30005],cnt=0,l,r,k=0;
	l=1,r=n;
	int L=1,R=n,mid;
	while(L<R){
		mid=(L+R)/2;
		if(query(0,mid-1))R=mid;
		else L=mid+1;
	}
	l=r=L;
	p[l]=0;
	for(int i=1;i<n;i++){
		if(k>i){
			p[pos[cnt--]]=i;
			continue;
		}
		int t=query(0,r-1);
		if(t<=i){
			while(t<=i){
				r++;
				pos[++cnt]=r;
				t=query(l-1,r-1);
			}
			cnt--;
			p[r]=i;
			k=t;
		}
		else{
			k=-114514;
			while(k<=i){
				l--;
				pos[++cnt]=l;
				k=query(l-1,r-1);
			}
			cnt--;
			p[l]=i;
		}
	}
	vector<int>g;
	for(int i=1;i<=n;i++)g.push_back(p[i]);
	return g;
}yy
