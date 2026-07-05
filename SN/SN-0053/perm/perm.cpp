#include "perm.h"
void init(int c, int t) {
    return;
}
const int N=30010;
int pre[N],bac[N],vis[N],cnt[N];
std::vector<int> perm(int n) {
    std::vector<int> b,w[N];
    b.resize(n);
    int idx=0;
    for(int i=n-2;i>=0;i--)
	{
		bac[i+1]=query(0,i);
//		std::cout<<bac[i+1]<<" ";
		if(bac[i+1]==0)
		{
			idx=i+1;
			break;
		}
	}
//	std::cout<<idx<<"\n";
    for(int i=1;i<n;i++)
	{
		if(i-1==idx)
		{
			pre[i-1]=0;
			break;
		}
		pre[i-1]=query(i,n-1);
		if(pre[i-1]==0) break;
	}
    int lst=n;
    for(int i=0;i<n;i++) vis[i]=cnt[i]=0;
    for(int i=0;i<n;i++)
    {
    	if(pre[i]!=lst)
    	{
    		b[i]=pre[i];
    		vis[pre[i]]=1;
    		lst=pre[i];
    		if(pre[i]==0) break;
		}
		else if(pre[i])
		{
			w[pre[i]].push_back(i);
		}
	}
	lst=n;
	for(int i=n-1;i>=0;i--)
	{
		if(bac[i]!=lst)
		{
			b[i]=bac[i];
    		vis[bac[i]]=1;
    		lst=bac[i];
    		if(bac[i]==0) break;
		}
		else if(bac[i])
		{
			w[bac[i]].push_back(i);
		}
	}
	int now=0;
	for(int i=0;i<=n-1;i++)
	{
		if(!vis[i])
		{
			while((int)w[now].size()==cnt[now]) now++;
			b[w[now][cnt[now]++]]=i;
		}
	}
	return b;
}
