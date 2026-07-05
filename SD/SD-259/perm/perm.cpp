/*
SX_2026 Day2
SD SSFZ 505
第一次在赛场上看见交互题，至少没白来。 
由于不会用grader，手搓了一个简易的grader
能调试已经很好了 
我常常追忆过去。 
//freopen("perm.in","r",stdin);
//freopen("perm.out","w",stdout);
不会有人被交互题的freopen骗到吧 
被自己诈骗了，这正确率完全玄学的 但求多骗点分 
1~3 爆搜
特质 A O(n)次询问
还是大众分 
*/
#include "perm.h"
#include<bits/stdc++.h>
#define DEBUG std::cout<<"------------------------------\n";
void init(int c,int t)
{
	return;
}
int m;
int ps[20][20];
std::vector<int>aa;
std::vector<int>p;
int pos[30010]; 
int Mex(std::vector<int>a,int l,int r)
{
	int tn[200]={0};
	for(int i=l;i<=r;++i)
	{
		tn[a[i]]++;	
	}	
	for(int i=0;i<=100;++i)
	{
		if(!tn[i])
		{
			return i;
		}
	}
	return 100;
}
int n;
//int query(int l,int r)
//{
//	if (l < 0 or r > n - 1 or l > r) {
//        std::cout << "Invalid operation." << std::endl;
//        exit(0);
//    }
//    m++;
//	return Mex(aa,l,r);
//}
int vis[20];
bool isending=false;
void dfs(int u,int n)
{
	if(isending)
	{
		return;
	}
	if(u==n)
	{
		for(int i=0;i<=n-1;++i)
		{
			for(int j=i;j<=n-1;++j)
			{
				if(Mex(p,i,j)!=ps[i][j])
				{
					return;
				}
			}
		}
		isending=true;
		return;
	}	
	else
	{
		if(isending)
		{
			return;
		}
		for(int i=0;i<=n-1;++i)
		{
			if(!vis[i])
			{
				vis[i]=1;
				p.push_back(i);
				dfs(u+1,n);
				if(isending)
				{
					return;
				}
				vis[i]=0;
				p.pop_back();
			}
		}
	}
}
std::vector<int> perm(int n)
{
	isending=false;
	p.clear();
	if(n<=10)
	{
		for(int i=0;i<=n-1;++i)
		{
			for(int j=i;j<=n-1;++j)
			{
				ps[i][j]=query(i,j);
			}
		}
		dfs(0,n);
	}
	else
	{
		for(int i=1;i<=n;++i)
		{
			p.push_back(-1); 
		}
		if(query(0,0)==1)
		{
//			DEBUG;
			int lp=1;
			int lv=0;
			p[0]=0;
			for(int i=1;i<=n-1;++i)
			{
//				DEBUG;
				int now=query(0,i);
				if(now>lv+1)
				{
					int k=i;
					while(k>=0&&k>=lp&&lv+1<now)
					{
						if(p[k]==-1)
						{
							p[k]=++lv;
						}
						k--;
					}
				}
			}
			return p;
		}
		
		int l=0;
		int r=n-1;
		while(l<r)
		{
			int mid=l+r>>1;
			int res=query(l,mid);
			if(res>0)
			{
				r=mid;
			}
			else
			{
				l=mid+1;
			}
		}
//		std::cout<<r<<std::endl;
		int p0=r;//pos 0
		int lp=p0;
		int lv=0;
		p[p0]=0;
		for(int i=p0+1;i<=n-1;++i)
		{
			int now=query(p0,i);
			if(now>lv+1)
			{
				int k=i;
				while(k>=0&&k>=p0&&now>lv+1)
				{
					if(p[k]==-1)
					{
						p[k]=++lv;
					}
					k--;
				}
			}
		}
		for(int i=p0-1;i>=0;--i)
		{
			int now=query(i,n-1); 
			if(now>lv+1)
			{
				int k=i;
				while(k<=n-1&&now>lv+1)
				{
					if(p[k]==-1)
					{
						p[k]=++lv;
					}
					++k;
				}
			}
		}
	
	}
	return p;
}
//int main()
//{
//	int c,t;
//	int lastm=-1;
//	std::cin>>c>>t;
//	while(t--)
//	{
//		m=0;
//		std::cin>>n;
//		for(int i=1;i<=n;++i)
//		{
//			int x;
//			std::cin>>x;
//			aa.push_back(x);
//		}
//		std::vector<int>ans=perm(n);
////		for(int i=0;i<ans.size();++i)
////		{
////			std::cout<<ans[i]<<" ";
////		}
////		std::cout<<"\n";
//		for(int l=0;l<=n-1;++l)
//		{
//			for(int r=l;r<=n-1;++r)
//			{
//				int resa=Mex(aa,l,r);
//				int resb=Mex(ans,l,r);
//				if(resa!=resb)
//				{
//					std::cout<<"Wrong Answer!\n";
//					return 0;
//				}
//			}
//		}
////		for(int i=0;i<ans.size();++i)
////		{
////			std::cout<<ans[i]<<" ";
////		}
////		std::cout<<"\n";
//		m=std::max(lastm,m);
//		lastm=m;
//	}
//	std::cout<<"Correct.\n"<<m;
//	return 0;
//}
/*
0 1
11
3 4 2 0 6 5 9 10 1 8 7
*/
