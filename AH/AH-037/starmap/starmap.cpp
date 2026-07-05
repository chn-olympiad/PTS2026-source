#include "starmap.h"
#include<bits/stdc++.h>
struct node
{
	int id, len;
};
bool cmp(node x, node y)
{
	if(x.len!=y.len) return x.len<y.len;
	else return x.id<y.id;
}
bool cmp1(node x, node y)
{
	return x.id<y.id;
}
void init(int c, int t) {
    return;
}
std::vector<std::vector<int> > ans;
std::vector<node> jd;
int flag=0;
void DFS(int n, int no, int cnt, std::vector<int> vis, std::vector<std::vector<int> > tu, int p)
{
	if(flag==1) return;
	vis[no]=1;
	for(int i=1;i<=n;i++)
	{
		if(tu[no][jd[i].id]==0 && vis[jd[i].id]==0)
		{
			ans[p].push_back(jd[i].id);
			cnt--;
			if(cnt==0)
			{
				flag=1;
				return;
			}
		}
	}
	for(int i=0;i<ans[p].size();i++)
	{
		if(vis[ans[p][i]]==0)
		{
			vis[ans[p][i]]=1;
			DFS(n,no,cnt,vis,tu,p);
		}
	}
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
	std::vector<std::vector<int> > tu(n+1,std::vector<int>(n+1,0));
	jd.resize(n+1);
	ans.clear();
	for(int i=1;i<=n;i++)
	{
		jd[i].id=i;
		jd[i].len=0;
	}
	for(int i=0;i<m;i++)
	{
		tu[u[i]][v[i]]=1;
		tu[v[i]][u[i]]=1;
		jd[u[i]].len++;
		jd[v[i]].len++;
	}
	for(int i=1;i<=p;i++)
	{
		std::sort(jd.begin()+1,jd.end(),cmp);
		int cs=jd[1].id;
		ans.push_back({cs});
		flag=0;
		DFS(n,cs,k-1,std::vector<int>(n+1,0),tu,i-1);
		std::sort(jd.begin()+1,jd.end(),cmp1);
		for(int j=0;j<ans[i-1].size();j++)
		{
			for(int l=j+1;l<ans[i-1].size();l++)
			{
				int U=ans[i-1][j], V=ans[i-1][l];
				if(tu[U][V]==0)
				{
					tu[U][V]=tu[V][U]=1;
					jd[U].len++;
					jd[V].len++;
				}
				else
				{
					tu[U][V]=tu[V][U]=0;
					jd[U].len--;
					jd[V].len--;
				}
			}
		}
		//std::cout << ans[i-1].size() << "\n";
		//for(int j=0;j<ans[i-1].size();j++)
		//{
			//std::cout << ans[i-1][j] << " ";
		//}
		//std::cout << "\n";
		//for(int j=1;j<=n;j++)
		//{
			//for(int l=1;l<=n;l++)
			//{
				//std::cout << tu[j][l] << " ";
			//}
			//std::cout << "\n";
		//}
		//for(int j=1;j<=jd.size();j++)
		//{
			//std::cout << jd[j].id << " " << jd[j].len << "\n";
		//}
		int flag=0;
		for(int i=1;i<=n;i++)
		{
			if(n-jd[i].len>=k)
			{
				flag=1;
				break;
			}
		}
		if(flag==0 || i==p)
		{
			int sum=0;
			for(int j=1;j<=n;j++)
			{
				sum+=jd[j].len;
			}
			report(sum/2);
			for(int j=0;j<i;j++)
			{
				invert(ans[j]);
			}
			return;
		}
	}
}
