#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c, int t)
{
	return ;
}
vector<int> perm(int n)
{
	vector<int> ans(n);
	vector<bool> flag(n);
	int point=0,pos=1,cnt=1;
	//n^2:
	/*for(int i=0,lpos=-1,rpos=n;i<n;i++)//寻找数字i 
	{
		if(!i)//0特殊找
		{
			for(int j=0;j<n;j++)
			{
				int t=query(j,j);
				if(t)
				{
					lpos=rpos=j;
					break;
				}
			}
		}
		else
		{
			for(int j=0;j<lpos;j++)
			{
				
			}
			for(int j=rpos+1;j<n;j++)
			{
				
			}
		} 
	}*/
	//logn to find 0:
	/*int l=0,r=n-1;
	int mid=(l+r)/2;
	while(l!=r)
	{
		int t=query(l,mid);
		if(t)
			r=mid;
		else 
			l=mid+1;
		mid=(l+r)/2; 
	}*/
	//mid=the position of 0
	for(int i=1;i<n;i++)
	{
		int t=query(0,i);
		if(t>point)
		{
			ans[i]=point;flag[point]=1;
			for(;cnt<=t-1;cnt++)
			{
				if(flag[cnt]==1)
					continue;
				while(ans[pos]!=0)++pos;
				ans[pos]=cnt;
			}
			point=t;
		}
	}
	return ans;
}
/*
T1构造+交互 ???? 
配置好环境变量,开写(为啥还要自己搞) 
以0为切入口,因为存在l=r,p中0的位置q中也一定为0
首先重点是寻找0的位置,最简单的方法就是每个位置找一遍,但O(n)太慢
考虑二分,由于存在0的部分返回一定非0,不存在0的部分返回一定为0,log(n)即可确定0的位置
得到0后,同理去得到1,2,...,n,复杂度nlogn,有点慢
实际上两边的数字也可以确定O(2)
现在讨论连续的mex有什么性质:
1.mex中含0则list中一定没0
2.长度为k的mex为k,则其一定含有0~k-1中的所有数
因此保证ans的正确性,实际保证区间的连续性
eg: 
4 2 3 5 0 1
4 2 5 3 0 1
寻找含0的连续区间,只有[4,5],因此欲求正确性,仅需保证[4,5]为正确位置,且[3,3]不为2即可
故可以的答案有:
5,2,3,4,0,1 使用grader验证,错误:后滞的连续没有判断上
先确定一种O(n)的判断方法:logn先扎到0,然后0向外扩,先朝着1的方向,然后2,3,...,n
用一个指针记录判断的mex,这样就可以均摊O(n)查询了
同理构造,logn寻找0,从0开始往外拓,直到不为1为止,0,1的位置都已确定
但这样复杂度依旧很大,可以二分->从0的向左向右都二分,应当均摊logn
*/
