#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=30015;
int pre[N],suc[N];bool vis[N];
void init(int c, int t) {
    return;
}
inline bool cmp(int x,int y){
	int A=max(pre[x],suc[x]),B=max(pre[y],suc[y]);
	return A>B;
}
std::vector<int> perm(int n) {
	memset(vis,0,sizeof(vis));int pos=0;
	for(int i=n-1;i>=0;--i){
		suc[i]=query(0,i-1);
		if(!suc[i]){pos=i;break;}
	}
	for(int i=0;i<pos;++i)pre[i]=query(i+1,n-1);
	for(int i=pos;i<n;++i)pre[i]=0;
	for(int i=pos;i>=0;--i)suc[i]=0;
	vector<int> res(n),sh,ps;
	for(int i=0;i<n;++i)res[i]=-1;
	res[0]=pre[0],res[n-1]=suc[n-1];
	for(int i=1;i<n;++i)if(pre[i]!=pre[i-1])res[i]=pre[i];
	for(int i=n-2;i>=0;--i)if(suc[i]!=suc[i+1])res[i]=suc[i];
	for(int i=0;i<n;++i)if(res[i]!=-1)vis[res[i]]=1;else ps.push_back(i);
	sort(ps.begin(),ps.end(),cmp);
	for(int i=n-1;i>=0;--i)if(!vis[i])sh.push_back(i);
	for(int i=0;i<ps.size();++i)res[ps[i]]=sh[i];
    return res;
}
