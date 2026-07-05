#include <vector>
#include "perm.h"
using namespace std;
void init(int c,int T){return;}
int query(const int l,const int r);
vector<int> perm(int n){
	vector<int>ans(n,0),vis(n,0);
	if(n==1)return ans;
	int pl=0,pr=n-1,mx=n-1;
	ans[pl]=query(pl+1,pr),ans[pr]=query(pl,pr-1);
	vis[ans[pl]]=vis[ans[pr]]=1;
	while(pl+1<pr){
		while(mx && vis[mx])--mx;
		if(ans[pl]<ans[pr]){
			int tmp=query(pl,pr-2);
			if(tmp<ans[pr] && !vis[tmp])ans[--pr]=tmp;
			else ans[--pr]=mx;
			vis[ans[pr]]=1;
		}else{
			int tmp=query(pl+2,pr);
			if(tmp<ans[pl] && !vis[tmp])ans[++pl]=tmp;
			else ans[++pl]=mx;
			vis[ans[pl]]=1;
		}
	}
	return ans;
}
