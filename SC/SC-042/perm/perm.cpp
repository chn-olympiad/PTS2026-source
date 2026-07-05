#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int Test_id;
void init(int c, int t) {
	Test_id=c;
	return;
}
int N;
const int maxn=3e4;
int key[maxn+5],zero_pos;
std::vector<int> perm(int n) {
	N=n;
	vector <int> Ans(n,-1);
	for(int i=0;i<n;i++)key[i]=0;
	int pre,back;
	if(Test_id==9||Test_id==10){
		zero_pos=0;
		for(int i=0;i<N;i++)key[i]=query(0,i);
		pre=1;back=key[0];
	}else{
		zero_pos=n-1;
		for(int i=N-1;i>=0;i--){
			key[i]=query(0,i);
			if(!key[i])break;
			zero_pos=i;
		}
		pre=key[zero_pos];
		for(int i=0;i<=zero_pos;i++)key[i]=query(i,N-1);
		back=key[zero_pos];
	}
	Ans[zero_pos]=0;
	int lasmex=pre;
	for(int i=zero_pos+1;i<N;i++){
		if(key[i]!=lasmex){
			Ans[i]=lasmex;
			lasmex=key[i];
		}
	}
	lasmex=back;
	for(int i=zero_pos-1;i>=0;i--){
		if(key[i]!=lasmex){
			Ans[i]=lasmex;
			lasmex=key[i];
		}
	}
	vector <pair<int,int> > Q;
	vector <int> ton(N,0);
	for(int i=0;i<N;i++)if(~Ans[i])Q.emplace_back(Ans[i],i),ton[Ans[i]]=1;
	sort(Q.begin(),Q.end());
	int l=zero_pos,r=zero_pos,ID=0;
	while(ID<N&&ton[ID])ID++;
	for(int i=1;i<Q.size();i++){
		while(Q[i].second<l){
			l--;
			if(Ans[l]==-1)Ans[l]=ID++;
			while(ID<N&&ton[ID])ID++;
		}
		while(r<Q[i].second){
			r++;
			if(Ans[r]==-1)Ans[r]=ID++;
			while(ID<N&&ton[ID])ID++;
		}
	}
	while(l!=0){
		l--;
		if(Ans[l]==-1)Ans[l]=ID++;
		while(ID<N&&ton[ID])ID++;
	}
	while(r!=N){
		r++;
		if(Ans[r]==-1)Ans[r]=ID++;
		while(ID<N&&ton[ID])ID++;
	}
	return Ans;
}
// g++.exe grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
// perm.exe <perm2.in
//答案不唯一是关键
//找到 0 位置,然后向两端扩展,显然不包含0的区间的答案都为0
//考虑 1 的位置,向左右二分?第一个变化的位置为1
//注意到此时不同时包含0,1的区间都满足条件了
//那么以最小的包含0,1的区间为基础,中间缩成一个点,以上流程继续,这次找到的新点为 0,1区间的mex
//那么不难发现,中间未确定的随便填
//分析操作次数,找0的位置考虑二分 ceil(log n)
//每次向左右扩展,先check新点在左边还是右边,最多n次操作
//然后暴力扩展一步,这里均摊n-1次
//从1,n开始轮流向中间填卡的最满
//2 n+ceil(log n)
//考虑拓展时向左右同时走1步
//然后如果变了就左右选一边删除check是否不为lasmex,假设lasmex在左边,小区间为mex1,大区间为mex2
//若mex1==mex2,那么重复上面,
//若mex1!=mex2,那么mex1在相反的方向,均摊左右同时往外扩1,压过去即可,mex变化时,check mex是否不为之前找出的即可
//扩展L,R所需要的查询可以看作花费在[l,r]到lasmex的路径上
//然后mex1!=mex2的花费在另一边
//考虑答案怎么得到,那么按照已经填入的数去从小到大左右扩展填即可
//具体的维护一个[l,r]表示lasmex的区间,然后维护[L,R]表示当前往外压的区间
//所以有了n +log n,起码有90左右了,直接丢了?
//假了?,但是有80左右
//等等,没必要同时扩展,直接查[0,R]或[L,n-1]就完了?
//如果当前指针为lasmex,那么考虑到把相反的方向全查询了,所以可以根据[l,r]内的mex判定方向
//那么以0分界,左边查后缀,右边查前缀
//和前一个不同的就是要变化的位置
//90分了