#include "perm.h"
#include <vector>
#include <iostream>
using namespace std;
const int N=30010;
void init(int c, int t) {
    return;
}
int pre[N],suf[N],b[N];
vector<int>a;
bool vs[N];
std::vector<int> perm(int n) {
	int pos0=n;
	pre[0]=suf[n+1]=2*n;
	vs[0]=vs[n]=0;
	for(int i=1;i<=n;i++) pre[i]=suf[i]=0,b[i]=-1,vs[i]=0;
	b[0]=b[n+1]=-1;
	for(int i=1;i<n;i++){
		pre[i]=query(i,n-1);
		if(pre[i]!=pre[i-1]) b[i]=pre[i];
		vs[pre[i]]=1;
		if(pre[i]==0){
			pos0=i;
			break;
		}
	}
    for(int i=n;i>pos0;i--){
		suf[i]=query(0,i-2);
		if(suf[i]!=suf[i+1]) b[i]=suf[i];
		vs[suf[i]]=1;
	}
	vs[0]=1;
	a.clear();
	int l=pos0,r=pos0;
	b[pos0]=0;
	int now=0;
	while(1){
		while(l>=1&&b[l]>=0) --l;
		while(r<=n&&b[r]>=0) ++r;
		if(l==0&&r==n+1){
			for(int j=0;j<n;j++) a.push_back(b[j+1]);
			return a;
		}
		if(pre[l]<suf[r]){
			while(now<n&&vs[now]) ++now;
			b[l]=now;
			vs[now]=1;
			--l;
		}
		else{
			while(now<n&&vs[now]) ++now;
			b[r]=now;
			vs[now]=1;
			++r;
		}
	}
	for(int i=0;i<n;i++) a.push_back(i);
	return a;
}
