#include "perm.h"
#include<map>
#include<iostream>
#include<random>
using namespace std;
mt19937 rnd(132);
void init(int c, int t) {
    return;
}
map<pair<int,int>,int> mp; 
int qry(int l,int r)
{
//	cerr<<l<<" "<<r<<" : ";
	if(!mp.count({l,r})) mp[{l,r}]=query(l,r);
//	cerr<<mp[{l,r}]<<"\n";
	return mp[{l,r}];
}
std::vector<int> perm(int n) {
	mp.clear();
	int l=0,r=n-1,rw=n-1;
	while(l<=r)
	{
		int mid=l+r>>1;
		if(qry(0,mid)!=0)
		{
			r=mid-1;
			rw=mid;
		}
		else
		{
			l=mid+1;
		}
	}
	l=r=rw;
	vector <int> emp;
	vector <int> ans;
	ans.resize(n);
	ans[rw]=0;
	bool dir=0; //0向左，1向右 
	if(qry(0,rw)==1) dir=1;
	int k=1;
	int crd=1,crud=1;
	bool dud=0;
	while(l!=0&&r!=n-1)
	{
		int K=0;
		if(dir==1)
		{
			K=qry(l,n-1);
			if(k==K)
			{
				if(dud) crud++;
				else crd++;
				dir^=1;
				continue;
			}
			l--;
			while(k<K)
			{
				r++;
				int nk=qry(l,r);
				if(k!=nk)
				{
					ans[r]=k;
					for(int i=k+1;i<min(nk,K);i++)
					{
						ans[emp.back()]=i;
						emp.pop_back();
					}
					k=nk;
					if(nk>K)
					{
						ans[l]=K;
						for(int i=K+1;i<nk;i++)
						{
							ans[emp.back()]=i;
							emp.pop_back();
						}
						if((rnd()%(crd+crud))<crd)
						{
							dir^=1;
							dud=1;
						}
						else
						{
							dud=0;
						}
						break;
					}
					if(nk==K)
					{
						dir^=1;
						emp.push_back(l);
						break;
					}
				}
				else
				{
					emp.push_back(r);
				}
			}
		}
		else
		{
			K=qry(0,r);
			if(k==K)
			{
				if(dud) crud++;
				else crd++;
				dir^=1;
				continue;
			}
			r++;
			while(k<K)
			{
				l--;
				int nk=qry(l,r);
				if(k!=nk)
				{
					ans[l]=k;
					for(int i=k+1;i<min(nk,K);i++)
					{
						ans[emp.back()]=i;
						emp.pop_back();
					}
					k=nk;
					if(nk>K)
					{
						ans[r]=K;
						for(int i=K+1;i<nk;i++)
						{
							ans[emp.back()]=i;
							emp.pop_back();
						}
						if((rnd()%(crd+crud))<crd)
						{
							dir^=1;
							dud=1;
						}
						else
						{
							dud=0;
						}
						break;
					}
					if(nk==K)
					{
						dir^=1;
						emp.push_back(r);
						break;
					}
				}
				else
				{
					emp.push_back(l);
				}
			}
		}
//		for(int w:ans) cerr<<w<<" ";
//		cerr<<"\n"<<k<<"\n";
	}
	while(l!=0)
	{
		l--;
		int nk=qry(l,r);
		if(nk!=k)
		{
			ans[l]=k;
			for(int i=k+1;i<nk;i++)
			{
				ans[emp.back()]=i;
				emp.pop_back();
			}
			k=nk;
		}
		else
		{
			emp.push_back(l);
		}
	}
	while(r!=n-1)
	{
		r++;
		int nk=qry(l,r);
		if(nk!=k)
		{
			ans[r]=k;
			for(int i=k+1;i<nk;i++)
			{
				ans[emp.back()]=i;
				emp.pop_back();
			}
			k=nk;
		}
		else
		{
			emp.push_back(r);
		}
	}
	return ans;
}
/*
诡异指数满天星
不包含 0 的都不用管
那 0 的位置要对，分治出 0 的位置
然后两边也要对，这是啥情况？
n=100 要线性？
我能确定 1 的位置
假如我确定了 [0,k-1] 的位置，k 的位置怎么确定？
如果 qry 一下发现 mex=k 那么 k 就会在里面，此时可以乱放的
否则去二分 k 的位置
这样做最差是 nlogn 的
他想让我们做到线性
注意可以双指针做到 2n+log 
具体来说就是往两边慢慢扩展
精细实现可以做到 n+log+1
哦还是 2n+log+1
有 80 分牛逼吗
这还能优化？
可能这是对的，分析一下
不是对的
关键一步：我换边询问长的时候，另一边多选一位
假如旧 k 是新 k-1
不好搞哦 
精细实现到 2n 吧，把最开始的二分融合进去即可 
不是为什么能 n 啊？
哦
我先查长，然后滚的时候另一边多一位
哦那就 n 了 
*/ 
