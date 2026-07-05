#include "perm.h"
bool canb=false;
void init(int c, int t) {
	if(c==9||c==10) canb=true;
    return;
}
std::vector<int> perm(int n) {
	if(canb){
		vector<int> px(n,0);
		vector<bool> vis(n,false);
		vis[0]=true;
		int la=0;
		for(int i=1;i<n;i++){
			int u=query(0,i);
			if(u!=la){
				la=u;px[i]=u;vis[u]=true;
			}
		}
		for(int i=1,j=0;i<n;i++){
			while(vis[j]) j++;
			if(px[i]==0){
				px[i]=j;vis[j]=true;
			}
		}
		return px;
	}
	vector<int> px;
	for(int i=0;i<n;i++) px.push_back(i);
	return px;
}
