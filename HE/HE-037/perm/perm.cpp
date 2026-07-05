#include"perm.h"
void init(int c, int t){
    return;
};
std::vector<int> perm(int n){
	n--;
	int l=1,r=n-1,x;
	std::vector<int> ans(n+5);
	std::vector<bool> vis(n+5);
	while(l<r){
		x=query(l,n);
		if(!vis[x]) ans[l-1]=x;
		vis[x]=1;
		l++;
		x=query(1,r);
		if(!vis[x]) ans[r+1]=x;
		vis[x]=1;
		r--;
	}
	for(int i=0;i<=n;i++)
		if(!vis[i]) for(int j=0;j<=n;j++)
			if(!ans[j]) ans[j]=i;
	return ans;
};
