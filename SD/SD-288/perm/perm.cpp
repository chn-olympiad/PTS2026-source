#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

void init(int c, int t) {
    return;
}
vector<int> perm(int n) {
	vector<int> ans;
	memset(ans,0,sizeof(ans)); 
//	//找0
//	int l = 0;
//	int r = n-1;
//	bool y[30020];
//	memset(y,0,sizeof(y));
//	int m = query(l,l+r/2);
//	while (l!=r)
//	{
//		if (m==0)
//		{
//			l = l+r/2;
//			m = query(l,l+r/2);
//		}
//		else
//		{
//			r = l+r/2;
//			m = query(l,l+r/2);
//		}
//	}
//	ans [l] = 0;
//	y[0] = 1; 
	//不想打了
	//本来都快打完了
	//tmd文件突然炸了
	//不知道DEV突然发什么神经
	//源代码已经乱码炸了
	//++
	//要不还是退役算了
	//md
	//sb交互题
	//神tm读入exe覆盖我cpp
	//甚至没有弹窗
	//c
	//++
	//打个特殊性质B算了
	//反正本来也没几分
	//再也不想打交互题了
	//再也不打OI了
	//tmd最后半个小时给我出这事儿 
//AFO 再见
	int m,mm;
	m = query(1,n-1);
	ans[0] = m;
	int l = 2;
	while (m>mm)
	{
		mm = query(l,n-1);
		ans [l-1] = mm;
		m = mm;
		l++;
	}
	m = query(0,n-2);
	int r = n-3;
	ans [n-1]=m;
	while (m>mm)
	{
		mm = query (0,r);
		ans[r+1] = mm;
		m = mm;
		r--;
	}
	return ans;
}
