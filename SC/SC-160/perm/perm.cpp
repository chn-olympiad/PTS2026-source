#include "perm.h"
#include<bits/stdc++.h> 
using namespace std;
void init(int c, int t) {
    return;
}
int P[300002],vis[300002]; //记录答案 
vector<int> ve;
std::vector<int> perm(int n)
{
    memset(P,-1,sizeof P);
    memset(vis,0,sizeof vis);
    ve.clear();
    int l=0,r=n-1;
	while(l<=r)
    {
    	int mid=l+r>>1;
    	if(query(l,mid)==0) l=mid+1;
    	else r=mid-1;
	}
	//找0点 
	P[l]=0;
	vis[0]=1;
	int L=l,R=l; //LR:每次操作后，必包含区间 
	for(int i=1;i<=n-1;)
	{
//        std::cout<<i<<" ";
		int qwq=i+1;
		if(query(0,R)>i) //答案在左边 
		{
			int l=0,r=L-1;
			
			//找新点 
			while(l<=r)
			{
				int mid=l+r>>1;
				if(query(mid,R)>i) l=mid+1; //答案在右区间，缩左边 
				else r=mid-1; //答案在左区间 
			}
			l=r;
//			l--;
			//赋值 
			qwq=query(l,R);
			P[l]=i;
			vis[P[l]]=1;
			L=l;
			if(i+1!=qwq) //区间内还有比它更大的数，则赋值（顺序无所谓） 
			{
				int awa=i+1;
				for(int j=L+1;j<=R;j++) 
				{
					if(awa==qwq) break;
					if(P[j]==-1)
					{
						vis[awa]=1;
						P[j]=awa;
						awa++;
					}
				}
			}
		}
		else //答案在右边 
		{
			int l=R+1,r=n-1;
			while(l<=r)
			{
				int mid=l+r>>1;
				if(query(L,mid)>i) r=mid-1; //答案在左区间，缩右边 
				else l=mid+1; //答案在右区间 
			}
//			l=++r;
			qwq=query(L,l);
			P[l]=i;
			vis[P[l]]=1;
			R=l;
			if(i+1!=qwq)
			{
				int awa=i+1;
				for(int j=L;j<R;j++)
				{
					if(awa==qwq) break;
					if(P[j]==-1)
					{
						vis[awa]=1;
						P[j]=awa;
						awa++;
					}
				}
			}
		}
		i=qwq;
	}
//	std::cout<<"\n";
	for(int i=0;i<n;i++)
	{
//		std::cout<<P[i]<<" ";
		ve.push_back(P[i]);
	}
//	std::cout<<"\n";
    return ve;
}