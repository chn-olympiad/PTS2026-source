#include "perm.h"
int vis[30005],ans[30005];
std::vector<int> res; 
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	int lst=-1;res.clear();
	for(int i=0;i<n;i++) vis[i]=ans[i]=-1;
	for(int i=1;i<=n-1;i++)
	{
		int now=query(i,n-1);
		if(now!=lst) ans[i-1]=now,vis[now]=i-1;
		lst=now;
		if(now==0) break;
	}
	int pos=0,r=vis[0],l=vis[0];
	while(r<n-1)
	{
		while(vis[pos+1]!=-1)
		{
			while(vis[pos+1]!=-1)
			{
				pos++;l=std::min(l,vis[pos]);
			}
			int now=query(l,r);
			if(now!=pos+1)
			{
				int L=l;
				for(int i=now-1;i>=pos+1;i--)
				{
					while(ans[L]!=-1) L++;
					ans[L]=i,vis[i]=L;
				}
				pos=now-1;
			}
		}
		r++;
		int now=query(l,r);
		if(now!=pos+1)
		{
			ans[r]=pos+1,vis[pos+1]=r;
			int L=l;
			for(int i=now-1;i>pos+1;i--)
			{
				while(ans[l]!=-1) l++;
				ans[l]=i,vis[i]=l;
			}
		}		
	}
	pos=n-1;
	for(int i=0;i<n;i++) if(ans[i]==-1)
	{
		while(vis[pos]!=-1) pos--;
		ans[i]=pos;vis[pos]=i;
	}
	for(int i=0;i<n;i++) res.push_back(ans[i]);
    return res;
}