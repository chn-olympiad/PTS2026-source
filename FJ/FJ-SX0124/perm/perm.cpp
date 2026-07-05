//一个区间MEX为0，其子区间MEX也为0
//若两个区间无交集，则必然有一个MEX为0
//i,j能换位置的条件是，mex[0,j-1]<a[i]&&mex[i+1,n]<a[j]
//由此得出不可交换的条件，如果一个点不可以和所有点交换位置，那么它就是定值
//根据这个可以推出
//z<i mex[0,i]<a[i+1];z>i mex[i+1,n]<a[i]可以交换 0 不可以与任何地方交换
//13：04 give up
//好难啊一点东西都推不出来
//今年不会要1紫5黑了吧
//我感觉这题不简单，肯定不止蓝
//--------luogu(1206663) CF(8008008) AT(AT8008008)
//13:15 我好饿
//收到更改信息迟了，延迟了15分钟，可能要把我饿死了
//没招了，继续看T1
//注意到MEX有单调性，考虑一下性质B
//0在中间，那么左右的MEX小于对面的第一个元素
//输出有序数列看看吧，我要四掉了，15分钟也不够干啥啊
//13:35 还要发呆10分钟，T1恐怖如斯不可战胜
//气死我了，回家我就看SOLUTION然后A掉
//TeamA$2026SX_Day2*WA~
//13：39 WC走起
//我丢这题整个考场几乎所有人都忘记写freopen了
//不是怎么还有人不写main函数
//漫无目的的学习就像出海航行没有指南针
//每天醒来，叫醒自己的不是。。。-----师大厕所
#include "perm.h"
#include<stack>
using namespace std;
int p[500050],cc;
void init(int c,int t){
	cc=c;
}
std::vector<int> perm(int n){
	if(cc!=9&&cc!=10){
		vector<int>a(n);
		for(int i=0;i<n;i++){
			a[i]=i;
		}
		return a;
	}
	vector<int>a(n);a[0]=0;
	stack<int>b;
	for(int i=0;i<n;i++){
		p[i]=query(0,i);
	}
	int ls=0;
	for(int i=1;i<n;i++){
		if(p[i]>p[i-1]){
			int k=p[ls],j=i;
			for(;j>ls&&k<p[i];j--,k++){
				a[j]=k;
			}
			if(k==p[i]){
				for(;j>ls;j--){
					b.push(j);
				}
			}
			while(k<p[i]){
				a[b.top()]=k;
				b.pop();k++;
			}
			ls=i;
		}
	}
	return a;
}
