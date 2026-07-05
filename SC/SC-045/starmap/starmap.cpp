#include<bits/stdc++.h>
using namespace std;
#include "starmap.h"

void init(int c,int t){
	freopen("starmap.in","r",stdin);
	freopen("starmap.out","w",stdout);
}

int n,m,k,p;
const int N=505;
bool mp[N][N];
int drg[N],ans; 
void BF(){
	ans=m;
	int ksp=k*(k-1)/2;
	vector<int> psbs;
	for(int j=1;j<(1<<n);j++){
		if(__builtin_popcount(j)==k) psbs.push_back(j);
	}
	vector<vector<int>> ops;
	for(int i=1;i<=p;i++){
		int mxm=0,mxj=0;
		for(int j:psbs){
			int con=0;
			for(int a=0;a<n;a++) if((j>>a)&1)
				for(int b=a+1;b<n;b++) if((j>>b)&1)
					con+=mp[a+1][b+1];
			if((ksp-2*con)>mxm){
				mxj=j,mxm=(ksp-2*con);
			}
		}
		if(!mxj) break;
		int j=mxj;
		int con=0;
		for(int a=0;a<n;a++) if((j>>a)&1)
			for(int b=a+1;b<n;b++) if((j>>b)&1)
				con+=mp[a+1][b+1];
		ans+=(ksp-con),ans-=con;
		vector<int> s;
		for(int a=0;a<n;a++) if((j>>a)&1) s.push_back(a+1);
//				cerr<<"KS "<<ksp<<" : "<<con<<" rer "<<ksp-2*con<<"\n";
//				cerr<<"Take op: ";
//				for(int i:s) cerr<<i<<" ";
//				cerr<<"\n";
		for(int a=0;a<n;a++) if((j>>a)&1)
			for(int b=a+1;b<n;b++) if((j>>b)&1)
				mp[a+1][b+1]^=1,mp[b+1][a+1]^=1;	
		ops.push_back(s);
	}
	report(ans);
	for(auto i:ops) invert(i);
}
void k3(){
	vector<int> vec;
	for(int i=1;i<=n;i++) vec.push_back(i);
	sort(vec.begin(),vec.end(),[&](int a,int b){
		return drg[a]<drg[b];
	});
	ans=m;
	vector<vector<int>> ops;
	for(int i:vec){
		vector<int> unc;
		for(int j=1;j<=n;j++){
			if(!mp[i][j] and i!=j) unc.push_back(j);
		}
		while(unc.size()>1){
			int a=unc.back();unc.pop_back();
			int b=unc.back();unc.pop_back();
			ans=ans+(mp[a][b]?1:3);
			ops.push_back(vector<int>{i,a,b});
			mp[a][b]^=1,mp[i][a]^=1,mp[i][b]^=1;
			mp[b][a]^=1,mp[a][i]^=1,mp[b][i]^=1;
		}
	}
	report(ans);
	for(auto i:ops) invert(i);
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	for(int i=1;i<=n;i++){
		ans=0,drg[i]=0;
		for(int j=1;j<=n;j++) mp[i][j]=0;
	}
	for(int i=0;i<m;i++){
		mp[u[i]][v[i]]=mp[v[i]][u[i]]=1;
		drg[u[i]]++,drg[v[i]]++;
	}
	::n=n,::m=m,::k=k,::p=p;
	
	if(k==3) k3();
	else BF();
}
/*
这个题意是你可以选择一个大小为 k 的子图然后把它变成反图
问你最后总边数最大多少，并且需要给出方案
然后可以做操作的次数至少是完全图的边数
T3 太复杂了，我们还是权力冲 T2
假如 k=2 那么是宝宝题
我们考虑当前选定了一个集合 S，
然后我们把其中一个元素 a 换成集合外的元素 b，
那么我们可以算出一个收益
我们考虑最终的情况，就是有些边被放弃了
先不管次数限制。
考虑如果剩下的块数不小于 k，那么我们能用一次操作使其合并，故
最后块的总数肯定小于 k，最后也不可能存在大小不小于 k 的独立集
那么我们有这样的策略就是只要每次都找一个赚的集合去操作就好了么
这样必然不可能超过的，我们先考虑实践这个策略，考虑 k=3
那么这里面边的数量不能超过 k(k-1)/4，也就是 1，注意如果能整除
则需要 -1，要不然保证不了次数
那么按照这种策略知道找不到可行集合为止，难道就很好了吗？
我也不知道，但是从直觉上讲是对的，因为
我们考虑现在已经没有任何集合的边数会赚了，
假如取消之后又能赚了，那么显然少的肯定只是你取消掉的这些边，
那你至多就是把取消的边赚回来——毕竟如果有额外收益那么你
不必要执行取消的操作，而是可以直接连接，但是问题是现在已经
没有集合能赚了，所以矛盾，因此不断操作能赚的集合直到最后必然是
最优的。
那么现在的问题就是如何找到能赚的集合
同时操作是有结合律和交换律的，因此没必要操作同一个集合
因此现在我们对于 k=3 直接枚举三个点即可 
选手程序可能只有 1.5s 可以用，但是 Tn^3 还是太大了
从直观上说，我们应该选择一个度数最小的点作为基点，
只要它还有 2 个点未与其连边，这样做就必然是赚的，
同时根据结合律和交换律，我们又必然不需要重复考虑，确实，
反正是赚的，你再怎么考虑都不可能逆转势能
先试试 
但是从直觉上说，先处理度数少的就不用再返回去操作了
但是轮到暴力组合，又怎么办呢 
这个感觉是完全不可能多项式的题目啊
我觉得应该考虑随机化乱搞了
考虑每次退火来找出点集 
不过可以发现的是，对于三个的情况，如果直接从小度到大度是可以的 
*/