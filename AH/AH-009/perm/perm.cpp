#include "perm.h"
#include "bits/stdc++.h"
using namespace std;
#define pii pair<int,int>
#define fir first
#define sec second
#define mkp make_pair
void init(int CT,int T){return;}
const int N=1e5+5;
int a[N],n,P=0;
int ASK(int l,int r){if(l>r)return 0;return query(l,r);}
int premn[N],sufmn[N];
pii b[N];int tot=0;
bool vis[N];
vector<int> perm(int n){
	for(int i=0;i<n;i++){
		premn[i]=ASK(i+1,n-1);
		if(premn[i]==0){
			P=i;break;
		}
	}
	for(int i=n-1;i>P;i--){
		sufmn[i]=ASK(0,i-1);
	}
	for(int i=0;i<n;i++)vis[i]=0;
	vis[0]=1,a[P]=0;
	tot=0;
	for(int i=0;i<P;i++){
		if(i==0){
			a[i]=premn[i],vis[a[i]]=1;
			continue;
		}
		if(premn[i]!=premn[i-1]){
			a[i]=premn[i],vis[a[i]]=1;
		}else b[++tot]=mkp(premn[i],i);
	}
	for(int i=n-1;i>P;i--){
		if(i==n-1){
			a[i]=sufmn[i],vis[a[i]]=1;
			continue;
		}
		if(sufmn[i]!=sufmn[i+1]){
			a[i]=sufmn[i],vis[a[i]]=1;
		}else b[++tot]=mkp(sufmn[i],i);
	}
	sort(b+1,b+1+tot);
	for(int i=n-1;i;i--)if(!vis[i]){
		auto [x,p]=b[tot];
		a[p]=i,tot--;
	}
	vector<int>ans;
	for(int i=0;i<n;i++)ans.emplace_back(a[i]);
	return ans;
}

//我朝，唐题！
//考虑 0 的位置 x
//则：
/*
对于 l>x 或 r<x 结果都为 0
只需要考虑跨过 x 的区间
则可以对前缀 [0,x) 问出 premn
对后缀 (x,n) 问出 sufmn
则现在所有有效区间的答案都是这两个拼起来的
直接构造即可
*/
