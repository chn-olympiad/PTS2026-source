#include "perm.h"
const int inf=1e9;
int fa[30100],a[30100];
int fnd(int x){
	if(x==fa[x]) return x;
	return fa[x]=fnd(fa[x]);
}

void init(int c, int t) {
    return;
}
int vis[30100];
std::vector<int> perm(int n) {
    for(int i=0;i<=n;i++){
    	fa[i]=i;
    	a[i]=-1;
    	vis[i]=-1;
	}
	int pre=-1,edng=0;
	for(int i=1;i<n;i++){
		int x=query(i,n-1);
		if(x!=pre){
			a[i-1]=x;
			pre=x;
			vis[x]=i-1;
			fa[i-1]=i;
		}if(x==0){
			edng=i-1;
			break;
		}
	}
	pre=-1;
	for(int i=n-2;i>=edng;i--){
		int x=query(0,i);
		if(x!=pre){
			a[i+1]=x;
			fa[i+1]=i+2;
			vis[x]=i+1;
			pre=x;
		}
	}
	int Rl=vis[0];
	for(int i=0;i<n;i++){
		if(vis[i]==-1){
			int pt=fnd(Rl);
			a[pt]=i;
			vis[i]=pt;
			fa[pt]=pt+1;
		}
		Rl=std::min(Rl,vis[i]);
	}
	std::vector<int>vec;
	for(int i=0;i<n;i++){
		vec.push_back(a[i]);
	}
    return vec;
}
