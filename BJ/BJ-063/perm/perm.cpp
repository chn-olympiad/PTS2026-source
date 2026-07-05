#include <bits/stdc++.h>
#include<cstring>
#include "perm.h"
const int N=30010,INF=0x3f3f3f3f;
int mex[2][N];
int res[N];
std::vector<int> ans;
int fa[N];
int pre[N],nxt[N];
void init(int c, int t){
	return;
}
int find(int x){
	using namespace std;
	if(fa[x]!=x)
		fa[x]=find(fa[x]);
	return fa[x];
}
inline void erase(int x){
	using namespace std;
	fa[x]=x+1;
}
std::vector<int> perm(int n){
	using namespace std;
	memset(res,0x3f,sizeof res);
	memset(pre,0x3f,sizeof pre);
	memset(nxt,0x3f,sizeof nxt);
	for(int i=0;i<=n;++i)
		fa[i]=i;
	ans.clear();
	int p0=1;
	mex[0][n]=mex[1][1]=n;
	for(int i=n-1;i;--i){
		mex[0][i]=query(0,i-1);
		if(mex[0][i]==0){
			p0=i+1;
			break;
		}
	}
	for(int i=2;i<=p0;++i)
		mex[1][i]=query(i-1,n-1);
	res[p0]=0;
	erase(0);
	for(int i=p0;i<n;++i)
		if(mex[0][i]!=mex[0][i+1]){
			erase(mex[0][i]);
			res[i+1]=mex[0][i];
		}
	for(int i=2;i<=p0;++i)
		if(mex[1][i]!=mex[1][i-1]){
			erase(mex[1][i]);
			res[i-1]=mex[1][i];
		}
	for(int i=1;i<=n;++i)
		pre[i]=min(pre[i-1],res[i]);
	for(int i=n;i;--i)
		nxt[i]=min(nxt[i+1],res[i]);
	for(int i=1;i<=n;++i){
		if(res[i]!=INF)
			continue;
		int x=max(pre[i],nxt[i]);
		x=find(x);
		if(x==n)
			continue;
		res[i]=x;
		erase(x);
	}
	/*for(int i=1;i<=n;++i)
		printf("%d ",res[i]);
	puts("");*/
	for(int i=1;i<=n;++i)
		ans.push_back(res[i]);
	return ans;
}