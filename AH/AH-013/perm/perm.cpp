#include <vector>
#include <unordered_map>
#include "perm.h"
using namespace std;
const int N=30000;
int C;
void init(int c, int t) {
	C=c;
    return;
}
int L[N+5],R[N+5];
void del(int i){
	if(~L[i])R[L[i]]=R[i];
	if(~R[i])L[R[i]]=L[i];
}
unordered_map<int,int>Q[N+5];
int Query(int l,int r){
	if(Q[l].count(r))return Q[l][r];
	return Q[l][r]=query(l,r);
}
bool vis[N+5];
std::vector<int> perm(int n) {
	vector<int>ans(n,-1);
	for(int i=0;i<n;++i)L[i]=i-1,R[i]=i+1,vis[i]=0;
	R[n-1]=-1;
	for(int i=0;i<n;++i)Q[i].clear();
    if(C==9||C==10){
		int lst=1;ans[0]=0;del(0);
		for(int i=1,t;i<n;++i){
			t=Query(0,i);
			if(t!=lst){
				ans[i]=lst;del(i);
				for(int j=t-1,cur=L[i];j>lst;--j,cur=L[cur])ans[cur]=j,del(cur);
				lst=t;
			}
		}
		return ans;
	}
	if(C==11||C==12){
		int r=n-1;
		while(r&&(r==n-1||Query(0,r))){
			ans[r]=r?Query(0,r-1):0;
			--r;
		}
		int l=0;
		while(l<=r){
			ans[l]=l<n-1?Query(l+1,n-1):0;
			++l;
		}
		return ans;
	}
	int r=n-1,lst=n;
	while(~r&&(r==n-1||Query(0,r))){
		if(!r||Query(0,r-1)<lst){
			ans[r]=r?Query(0,r-1):0;
			lst=Query(0,r-1);
		}
		--r;
	}
	int l=0;lst=n;
	while(l<=r){
		if(l==n-1||Query(l+1,n-1)<lst){
			ans[l]=l==n-1?0:Query(l+1,n-1);
			lst=Query(l+1,n-1);
		}
		++l;
	}
	for(int i=0;i<n;++i)
		if(~ans[i])vis[ans[i]]=1;
	l=0;r=n-1;
	int cur=n-1;
	while(~cur){
		while(~ans[l])++l;
		while(~ans[r])--r;
		vis[cur]=1;
		if(ans[l-1]<ans[r+1])ans[r]=cur;
		else ans[l]=cur;
		while(~cur&&vis[cur])--cur;
	}
	return ans;
}
