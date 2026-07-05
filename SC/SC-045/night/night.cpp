#include<bits/stdc++.h>
using namespace std;
//const int N=205,K=3005;
//struct Func{
//	int a,b;
//	Func operator+(const Func &o){
//		return {a+o.a,b+o.b};
//	}
//	Func mul(int num){
//		return {a*num,b*num};
//	}
//};
//Func f[K][N][2];int n,k;
//tuple<int,int,int,int> frm[N];
//int fail[N],fcnt[N];char s[N];
//void Solve(){
//	for(int i=2,j=0;i<=n;i++){
//		while(j and s[j+1]!=s[i]) j=fail[j];
//		j+=(s[j+1]==s[i]),fail[i]=j;
//	}
//	for(int i=1;i<=n;i++){
//		int j=i;
//		while(j) fcnt[i]++,j=fail[j];
//	}
//	for(int i=0;i<=k;i++){
//		for(int j=0;j<n;j++){
//			for(int p:{0,1}){
//				for(char o:{'0','1'}){
//					if(o==s[j+1]){
//						if(j+1==n){
//							f[i+1][fail[n]][1]=f[i+1][fail[n]][1]+f[i][j]
//						}
//					}
//				}	
//			}
//		}
//	}
//}
int n,m;
deque<int> dq,req;vector<int> ans;
bool isok(int kt){
	if(!kt){
		if(dq==req){
			return true;
		}
		return false;
	}
	int a=dq[0],b=dq[1];
	ans.push_back(1);
	dq.pop_front(),dq.pop_front(),dq.push_back(a^b);
	if(isok(kt-1)) return true;
	dq.push_front(b),dq.push_front(a),dq.pop_back(),ans.pop_back();
	a=dq[dq.size()-2],b=dq[dq.size()-1];
	ans.push_back(2);
	dq.pop_back(),dq.pop_back(),dq.push_front(a^b);
	if(isok(kt-1)) return true;
	dq.push_back(a),dq.push_back(b),dq.pop_front(),ans.pop_back();
	return false;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false),cin.tie(nullptr);
	int Cid,Tsk;cin>>Cid>>Tsk;
	while(Tsk--){
		cin>>n>>m;
		dq.clear(),req.clear();
		for(int i=1,x;i<=n;i++) cin>>x,dq.push_back(x);
		for(int i=1,x;i<=m;i++) cin>>x,req.push_back(x);
		ans.clear();
		if(isok(n-m)){
			cout<<"Yes\n";
			for(int i:ans) cout<<i<<" ";
			cout<<"\n";
		}else{
			cout<<"No\n";
		}
	}
} 
/*
性质：我先吃了外圈的一些数，那么我可不可能继续吃内圈的数呢，这一点上，
是不可能的。我们通过这些观察，可以知道最终最多有一个数是吞噬
了外圈的数变过来的，其他的数都是元序列的一个区间，并且这些区间
长度都是 2 的次幂（这个特殊的数不一定）
最终序列的构成可能是，原序列
如果想要吞噬同侧的一个数，还要保持位置不变，必然需要同时吞噬右边的一个数
第一个判别，如果某位上变之前 1 的数量比变之后 1 的数量少，那么无解
而且 1 的数量差得是偶数
我们来考虑一种类似 KMP 的 DP
令 f_{k,b,0/1} 
表示当前已经有了 k 个小于 s 的子串，且当前串的最后几位匹配 s 的前缀，是否
已经有了 s，然后我们可以考虑枚举长度。 
我们可以考虑维护关于 len 的一次函数，这样我们无需枚举 
*/