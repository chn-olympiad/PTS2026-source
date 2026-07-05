#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+16;
void init(int c,int t){

}
vector<int> perm(int n){
	int l=0,r=n-1,p0;
	vector<int> res(n,-1);
	while(l<r){
		p0=(l+r)>>1;
		if(query(0,p0)>0)r=p0;
		else l=p0+1;
	}
	res[l]=0;
	for(int i=1;i<=n-1;i++){
		if(query(l,r)>i){
			for(int j=l+1;;j++)if(res[j]==-1){
				res[j]=i;break;
			}
		}
		else if(query(0,r)==i){//单调递增
			// cout<<"递增 ";
			int l1=r,r1=n-1,mid;
			while(l1<r1){//第一个大于i的
				mid=(l1+r1)>>1;
				if(query(l,mid)>i)r1=mid;
				else l1=mid+1;
			}
			res[r1]=i;r=r1;
		}
		else{
			// cout<<"递减 ";
			int l1=0,r1=l,mid;
			while(l1<r1){//第一个小于等于i的
				mid=(l1+r1)>>1;
				if(query(mid,r)<=i)r1=mid;
				else l1=mid+1;
			}
			res[l1-1]=i;l=l1-1;
		}
	}
	return res;
}

/*
现在也不太清楚该干什么，感觉我参加省选的行为十分意义不明。
一直做白日梦也很无聊，马上就会忘记自己梦的什么，干脆想到什么就写什么，打字的声音还能压力同桌睡觉的哥们。
（顺带一提，我很好奇为何有人能头悬空着睡觉）
为了防止老师过来看到我只写注解不写代码奇怪，我决定写个暴力。

首先是1～3，m<=100 n<=10 而10的子串只有45个，意味着我可以询问每一个子串，即得知每个子串的mex。
要求构造的序列为，每个q子串的mex=p子串的mex。
mex意味着，比它小的都出现过，比它大的不确定，因此单个询问容易确定0的位置。
任何不包含0的子串mex一定是0，无需考虑，之后只需从左到右询问包含0的子串mex，若从某一位置后询问的结果变为1，该位置为1。
之后从左到右询问包含1，0的子串，若不存在mex=2的位置，将2丢在1～0之间即可，若存在则确定2的位置。
以此类推，n^2内可得到符合条件的q。

优化：
1.从“包含区间”开始往左右探，存在单调性，通过“包”～1的mex和“包”～n的mex可确定为递增还是递减。
2.若待确定数字不在“包含区间”内，则“包含区间“的mex为该数字。

这样算下来跑得可能会很快(远小于nlogn)，估计能拿个60分。
但是我累了，先睡会再起来打。

好的打完了，10点想到11点然后打到12点半，主要时间花在调二分上了。
结果是n=100只需判断154次，别bug说不定能有60多，过了。
*/