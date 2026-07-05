#include<bits/stdc++.h>
using namespace std;
#include "perm.h"
vector<int> spaces;
vector<int> fans;
void init(int c,int t){
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
	spaces.resize(30002);
	fans.resize(30002);
	return;
}
const int N=3e4+5;
int savL[N],n,savR[N],ans[N];
inline int qry(int l,int r){
	if(l>r) swap(l,r);
	if(l==1 and r==n) return n;
//	cerr<<"Querying "<<l<<" "<<r<<"\n";
	if(l==1) return (savL[r]!=-1?savL[r]:(savL[r]=query(l-1,r-1)));
	if(r==n) return (savR[l]!=-1?savR[l]:(savR[l]=query(l-1,r-1)));
	return -1;
}
pair<int,int> Expand(int l,int r){
//	cerr<<"Expanding from "<<l<<","<<r<<"\n";
	if(qry(1,r)>qry(l,n)){//towards left
//	cerr<<"GO LEFT\n";
		int tgt=qry(l,n);
		int upp=0,nxt=0;
		for(int i=l-1;i>=1;i--){
			int res=qry(i,n);
			if(res>tgt){//finded
				ans[i]=tgt;
				upp=res,nxt=i;
//				cerr<<"Now Found "<<tgt<<" AT "<<i<<"\n";
				break;
			}
			spaces.emplace_back(i);
//			cerr<<"Push "<<i<<"\n";
		}
		upp=min(upp,qry(1,r));
//		cerr<<"We can ensure "<<tgt+1<<"~"<<upp-1<<" is here\n";
		for(int i=tgt+1;i<upp;i++){
//			cerr<<"Consume "<<spaces.back()<<" to storage "<<i<<"\n";
			ans[spaces.back()]=i;
			spaces.pop_back();
		}
//		cerr<<"Quit with "<<nxt<<","<<r<<"\n";
		return make_pair(nxt,r);
	}else{
//		cerr<<"GO RIGHT\n";
		int tgt=qry(1,r);
		int upp=0,nxt=0;
		for(int i=r+1;r<=n;i++){
			int res=qry(1,i);
			if(res>tgt){
				ans[i]=tgt;
				upp=res,nxt=i;
//				cerr<<"Now Found "<<tgt<<" AT "<<i<<"\n";
				break;
			}
			spaces.emplace_back(i);
//			cerr<<"Push "<<i<<"\n";
		}
		upp=min(upp,qry(l,n));
//		cerr<<"We can ensure "<<tgt+1<<"~"<<upp-1<<" is here\n";
		for(int i=tgt+1;i<upp;i++){
//			cerr<<"Consume "<<spaces.back()<<" to storage "<<i<<"\n";
			ans[spaces.back()]=i;
			spaces.pop_back();
		}
//		cerr<<"Quit with "<<l<<","<<nxt<<"\n";
		return make_pair(l,nxt);
	}
}
std::vector<int> perm(int n){
	::n=n;
	for(int i=0;i<=n+1;i++) savL[i]=savR[i]=ans[i]=-1;
	spaces.clear();
	int l,r;
	for(int i=1;i<=n;i++){
		if(qry(i,n)==0 or qry(i,n)==1){
			l=i-1;
			if(qry(i,n)==0) ans[l]=0;else ans[l]=1;
			break;
		}
	}
	for(int i=n;i>=1;i--){
		if(qry(1,i)==0 or qry(1,i)==1){
			r=i+1;
			if(qry(1,i)==0) ans[r]=0;else ans[r]=1;
			break;
		}
	}
	for(int i=l+1;i<r;i++) spaces.emplace_back(i);//cerr<<"Push "<<i<<"\n";
	for(int i=2;i<min(qry(1,r),qry(l,n));i++){
		ans[spaces.back()]=i;
		spaces.pop_back();
	}
	while(l>1 or r<n){
		tie(l,r)=Expand(l,r);
	}
	fans.clear();
	for(int i=1;i<=n;i++) fans.emplace_back(ans[i]);
//	cerr<<"Layout: ";
//	for(int i:fans){
//		cerr<<i<<" ";
//	}
//	cerr<<"\n";
	return fans;
}
/*
终于是考交互题了吗

猜排列，询问是区间 mex
这个判断正确的方式比较特殊，我们先来考察这个判断方式，到底
什么样的排列的各区间 mex 对应相等呢
首先，0 的位置必须相同，其次，1 的位置也必须相同，
原因是我们以 0 为一个端点，必然需求 1 的位置相同
接着，如果 2 不在 0~1 这个区间内，那么他们的位置必须相同，否则
不必相同，接着，如果 2 在 0~1 区间内，且 3 不在 0~1 区间内，
那么 3 的位置必须相同，如果 2 不在 0~1 区间内，那么 3 要么
必须在 0，1，2 围成的最大区间内，要么位置必须相同
总之，某个数如果不在当前钦定必须相对应的数围成的最大区间内，
那么他也必须保持位置相同

那么我们便可以得到一个询问策略，我们先 n 次询问找出 0，
然后自然能 n 次询问找出 1，接着，我们不询问包含 0，1 的区间都是
当我们询问 0~1 区间的时候，如果发现返回值是 k>=2，那么就说明
2~k-1 中的数都是确定在 0~1 内的，我们无需关心他们的具体位置
我们于是开始确定 k 是否位于 0~1 区间内，并可以利用 o(n) 次询问来确定
就这样一直问下去，当然，这个 o(n) 我们可以考虑变成 log 的

要想得到满分，我们必须仅使用 N 次询问，怎么办
我们考虑双指针，例如已经求出了 0~1 区间，现在用左右指针
指着 0 和 1，现在我们往左往右扩步并询问，实时检测
答案变化，并设定位置，这样，我们将只需要利用很少步数
我们对于 0~1，操作方式本质相同，
但是我们仔细考虑一下这部分，如果我们最开始随便设置指针，
然后我们是能找到 0 的位置，但是也可能因此错过 1 的位置，
这样我们便不能严格只使用 n 次了，同样的，
别处也是这样，总之我们每次都得猜目标是在那一边，
猜错了，那么询问就全都废了
你说得对，但是为什么不用一次询问来探路呢，就是问到最左和最右
这样，我们严格只需要 2n 次，但是这个时候得分已经很低了，怎么办
我们可以考虑重用探路：具体来讲
- 如果探路成功了，那么下一次就不需要再探路，可以直接使用这次的结果
- 如果探路失败了，那么向反方向扩展的过程中，我们就询问从失败端
到猜测位置，这样下一次也不再需要探路
所以我们完全不需要探路，我们的询问区间就从失败端一直询问到另一边的
指针即可，这样保证不会浪费次数
然后我们考虑这样的次数会不会超，完全不会，因为每询问一次必然代表着
一次指针的移动（把最开始放上指针也算一次移动）
为了避免实现上的繁琐，注意以下细节：
我们考虑缓存所有询问，这样不必在代码层面确保不重复询问，
同时，询问 1-n 的时候直接返回答案，不实际询问
然后最开始要放上两个不同位置的指针，避免
在同一侧又问左又问右
总之就是，一定只能在右端点从左向右问，一定只能在左端从右向左问
这样的话一定不会出问题的，当然找 0 这个操作可能使得
我们问超 1-2 次，但是考虑到实际上不需要询问 1-n 又能省 2 次，
所以最终次数没得问题
但是我们最好还是先找到 0-1，来防止麻烦
我们先从两边倒退着开始找就行了
然后这样其实也就已经做完了所有可用询问，并且正好多了 2 次又省 2 次

expected 100pts
*/