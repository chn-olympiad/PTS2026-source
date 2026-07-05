#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
namespace Elaina{
	int a[30005];
	bool u[30005];
	unordered_map<int,int>mp;
	vector<int>can,ans;
	void init(int tc,int t){}
	int getquery(int l,int r,int n){
		if(l==0&&r==n-1)return n;
		if(mp[l*40000+r])return mp[l*40000+r];
		return mp[l*40000+r]=query(l,r);
	}
	vector<int>main(int n){
		mp.clear();
		can.clear();
		ans.clear();
		for(int i=0;i<n;i++)a[i]=-1;
		int l=0,r=n-1,rc=n-1;
		while(l<r){
			int mid=l+r>>1;
			if(getquery(l,mid,n))r=mid;
			else l=mid+1;
		}
		int o=l,nxt=1;//0
		a[o]=0;
		while(l>0||r<n-1){
			int prel=l,prer=r;
			int c=0;
			if(o>=n/2){
				if(l>0){
					if(getquery(0,r,n)>nxt)c=1;
					else if(r<n-1)c=2;
				}
				else if(r<n-1)c=2;
				else assert(0);
			}
			else{
				if(r<n-1){
					if(getquery(l,n-1,n)>nxt)c=2;
					else if(l>0)c=1;
				}
				else if(l>0)c=1;
				else assert(0);
			}
			if(c==1){
				while(l>0){
					int f=getquery(--l,r,n);
					if(f>nxt){
						a[l]=nxt++;
						for(int i=l+1;i<prel;i++){
							if(nxt<f)a[i]=nxt++;
							else can.push_back(i);
						}
						while(nxt<f)a[can.back()]=nxt++,can.pop_back();
						break;
					}
				}
			}
			else if(c==2){
				while(r<n-1){
					int f=getquery(l,++r,n);
					if(f>nxt){
						a[r]=nxt++;
						for(int i=r-1;i>prer;i--){
							if(nxt<f)a[i]=nxt++;
							else can.push_back(i);
						}
						while(nxt<f)a[can.back()]=nxt++,can.pop_back();
						break;
					}
				}
			}
			else assert(0);
		}
		for(int i=0;i<=n-1;i++)ans.push_back(a[i]);
		return ans;
	}
	vector<int>mian(int n){
		ans.clear();
		for(int i=0;i<n;i++)a[i]=-1,u[i]=0;
		a[0]=query(1,n-1);
		a[n-1]=query(0,n-2);
		u[a[0]]=u[a[n-1]]=1;
		int l=1,r=n-2,mid=0,lmin=a[0],rmin=a[n-1],o=0,rc=n-1;
		if(a[0]==0)o=0;
		if(a[n-1]==0)o=n-1;
		while(l<=r){
			if(lmin<rmin){
				int w=query(0,r-1);
				if(w<rmin){
					a[r]=w;
					u[w]=1;
					rmin=w;
					if(a[r]==0)o=r;
				}else{
					while(u[rc])rc--;
					a[r]=rc;
					u[rc--]=1;
				}
				r--;
			}
			else{
				int w=query(l+1,n-1);
				if(w<lmin){
					a[l]=w;
					u[w]=1;
					lmin=w;
					if(a[l]==0)o=l;
				}else{
					while(u[rc])rc--;
					a[l]=rc;
					u[rc--]=1;
				}
				l++;
			}
		}
		for(int i=0;i<=n-1;i++)ans.push_back(a[i]);
		return ans;
	}
}
void init(int tc,int T){
	Elaina::init(tc,T);
}
vector<int>perm(int n){
	return Elaina::mian(n);
}

//TeamA$2026SX_Day2*AC~
//不对怎么有交互
//两个交互？？？？？
//爆炸了
//interactive+construction+meikandong
//第一次省选就这么炸裂吗
//8:35
//有个想法 
//首先二分确定0的位置，用15次 
//然后带着0往两边扩展，用29999次
//总共30014次
//不对这个不行
//先问一下[0,o]和[o,n-1]，确定哪个包含1，顺便可以确定不包含1那边的最小数 
//17次了
//先往包含1那边扩展
//然后扩展到1后往不包含1那边扩展
//确定0和1之后中间的可以乱填了
//然后每确定一个数，看看下一个数在哪边
//这样询问次数是2n+eps的
//9:14
//写好了
//9:23
//试了n=8和9的全排列，都没问题
//先看T2
//9:30
//T2怎么是IOI-style的传统题
//9:39
//T1造了点n=500的特殊数据
//发现询问次数大概是1.5n+eps
//发现可以卡到2n
//做了点优化，现在应该卡不到2n了
//T1估分：15(sub1)+(25*0.845)(sub2,160 queries)+(60*0.575)(sub3,45020 queries)=70.625
//如果每个点向下取整的话只有59分
//样例交互库怎么是n^3的
//9:55
//T2猜一下总是可以不超过p次操作取到最大值
//完了我怎么感觉我T2暴力都不会打
//看一下T3
//A性质树是菊花
//看了看大样例，A性质的时候答案只可能是0,1,2,3,4,7,9
//r=1的时候就是树上简单路径节点个数
//打个LCA即可
//10:21
//看看T2样例有什么性质
//感觉没啥我能注意到的性质啊
//10:23
//算了写T3吧
//测试点5和6就是暴力
//10:57
//T3节点的比较应该是，拿节点的子树出来，子树深度越大则节点越大，子树深度一样则比较所有子节点中最大的节点，以此类推，这样有个n^3暴力，和指数级暴力一个分，何意味
//11:04
//写了T3测试点2，估分59+0+4=63
//11:05
//我好像做过T2 k=3的情况
//好像是AT一道题
//11:23
//59+3+4=66
//11:25
//大胆猜个结论
//11:29
//好吧并不对
//仍然是59+3+4=66
//11:33
//怎么全是错在最后几组数据
//是多测没清空完吗
//还是说最后几组数据就是专门用来hack的
//11:50
//好像把k=3构造出来了
//59+12?+4=75?
//写T3暴力
//在所有树中随机生成应该是随机生成prufer序列，期望树高是根号的
//所以暴力应该是O(n^2 sqrt(n))
//12:07
//暴力写完了
//别给我说industry12没开满
//哦开满了
//估分59?+12?+20?=91?
//如果T1有小数分那day2可能就能上100了
//想想T1还能怎么优化
//
//!sale@Nov29,2025:AFO
//Lose@2026SX_Day1#AFO!
//Tuiyi$2026SX_Day2*WA~
//
//来Day2之前我认为省选出交互题的概率是0
//来Day2之后
//不仅有IOI-style的假交互
//还有真交互题
//
//赛季结束了。
//希望大家永远忘了我。
//
//12:20
//我怎么又在随机说话，想想T1优化要紧
//T1有没有可能，可以倍增
//
//这个区间询问n次mex还原序列会不会是经典问题
//到时候一看，别人都做过拿个全分100分，自己拿个部分分
//诶，询问一个[0,n-2]的区间是不是可以确定a_{n-1}
//询问mex就是相当于询问在补集中最小的整数
//是不是可以分治啊
//先试着构造一下
//n=2是平凡的
//n=3也是平凡的
//n=4
//这次开始有结果相同的序列了，比如{0,2,3,1}和{0,3,2,1}
//看看能不能构造出来询问次数<=4的方案
//先询问[0,2]，知道a_3
//再询问[1,3]，知道a_0
//后面很明显只有询问[0,1]和[2,3]有意义，也是平凡的
//吗？
//考虑询问[0,2]得到2
//询问[1,3]得到3 {3,?,?,2}
//询问[0,1]得到0 {3,1,0,2}
//所以也是平凡的
//n=5
//试着构造一下
//先询问[0,3]和[1,4]，得到a_0和a_4
//如果有0是简单的
//如果没有0
//询问[0,2]，得到min(a_3,a_4)
//换一种构造思路
//询问[1,4]得到a_0
//问出0就平凡了 
//询问[2,4]得到min(a_0,a_1)
//如果min(a_0,a_1)<a_0则可以确定a_1
//问出0就平凡了 
//如果min(a_0,a_1)=a_0则说明a_1比a_0大
//此时我们询问[4,4]得到 
//换一种构造思路
//先询问[0,3]和[1,4]得到a_0和a_4
//有0是平凡的
//没有0的话设a_0<a_4
//询问[0,2]得到min(a_3,a_4)
//如果min(a_3,a_4)=a_3则可以确定a_3
//如果min(a_3,a_4)=a_4则可以确定a_3>a_4>a_0
//感觉有思路，继续想
//询问[0,1]得到min(a_2,a_3,a_4)
//如果min(a_2,a_3,a_4)比min(a_3,a_4)小，则确定a_2
//如果min(a_2,a_3,a_4)等于min(a_3,a_4)则a_2>min(a_3,a_4)
//此时如果上面是第一种情况，确定a_3，则a_2>a_3>a_0
//如果上面是第二种情况，a_3>a_4>a_0，则确定a_2>a_4>a_0，但是不知道a_2和a_3的大小关系
//比如{1,0,4,3,2}和{1,0,3,4,2}都满足条件
//发现此时a_2和a_3谁是谁，对序列每个区间的mex都没有影响
//也是满足构造条件的
//然后如果出现了一个数<a_0，则换方向问
//比如现在是{2,0,4,1,3}
//问出[0,3]和[1,4]，得到a_0=2，a_4=3
//然后问[0,2]得到a_3=1
//此时继续问[0,1]不优，因为a_3不大于a_0了
//所以这里问[2,4]得到a_1=0，于是a_2=4
//似乎找出了询问次数=n的解法，写一下试试，还有30min
//13:04
//感觉不太行
//把问题弱化一下，变成一次询问一个前缀min或后缀min，找出符合条件的排列
//13:13
//???改了一下过了所有大样例和手造样例，包括n=8和9的全排列
//

/*
D:\-\perm>perm.exe<full-8.in
Correct.
8

D:\-\perm>perm.exe<full-9.in
Correct.
9

D:\-\perm>perm.exe<perm1.in
Correct.
6

D:\-\perm>perm.exe<perm2.in
Correct.
100

D:\-\perm>perm.exe<corner.in
Correct.
6

D:\-\perm>perm.exe<random-500.in
Correct.
500

D:\-\perm>perm.exe<special-500.in
Correct.
500

D:\-\perm>perm.exe<special-500-2.in
Correct.
500

D:\-\perm>perm.exe<special-500A.in
Correct.
500
*/

//13:15
//难道说？？？
//[0,100]+[3,12]+[4,20]=[7,132]
// 
//13:18
//放手一搏了 
