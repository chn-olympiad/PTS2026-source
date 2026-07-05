#include "perm.h"
void init(int c,int t){}
bool vis[30030];
int res[30030];
int res2[30030];
int N;
int qry(int l,int r)
{
	if(l==0&&r==N)return N;
	return query(l,r-1);
}
std::vector<int>perm(int n)
{
	std::vector<int>ans(N=n,-1);
	int p=0;
	for(int i=0;i<n;i++)vis[i]=0;
	for(int i=0;i<n;i++)if(res[i]=qry(i,n))p=i;else break;
	for(int i=p-1,las=res[p];i>=0;i--)if(res[i]!=las)vis[ans[i]=las]=1,las=res[i];
	for(int i=p;i<n;i++)res2[i]=qry(0,i+1);
	for(int i=p+1,las=res2[p];i<n;i++)if(res2[i]!=las)vis[ans[i]=las]=1,las=res2[i];
	std::vector<int>st;ans[p]=0;
	for(int i=1,l=p,r=p;i<n;i++)if(!vis[i])
	{
		while(res[l]<i)if(ans[l--]==-1)st.push_back(l+1);
		while(res2[r]<i)if(ans[r++]==-1)st.push_back(r-1);

		ans[st.back()]=i;st.pop_back();
	}
	return ans;
}