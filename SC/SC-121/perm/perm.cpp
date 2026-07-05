#include "perm.h"
#include <vector>
#include <algorithm>
#include <queue>
#include <iostream>
using namespace std;
void init(int c,int t){
	return;
}
const int N=1e5+5;
int a[N],b[N],c[N];
bool flg[N];
int f[N];
void initf(int n){
	for (int i=0;i<n;++i) f[i]=i;
} 
int find(int x){
	return f[x]==x?x:f[x]=find(f[x]);
}
bool chk(vector<int> v,int n){
	initf(n);
	for (int i=0;i<n;++i){
		f[v[i]]=find(v[i]+1);
		if (find(0)!=a[i+1]) return 0;
	}
	initf(n);
	for (int i=n-1;i>=0;--i){
		f[v[i]]=find(v[i]+1);
		if (find(0)!=b[i+1]) return 0;
	}
	return 1;
}
int lst1[N],lst2[N];
int l[N],r[N];
vector<pair<int,int>> qry[N];
vector<int> perm(int n){
	for (int i=0;i<=n+1;++i) flg[i]=a[i]=b[i]=0,c[i]=-1,l[i]=0,r[i]=1e9,qry[i].clear();
	int id;
	for (id=n-1;id>=1;--id){
		a[id]=query(0,id-1);
		if (a[id]==0) break;//在0的后面 
	}
//	id=n;
	for (int i=2;i<=id+1;++i) b[i]=query(i-1,n-1);
	b[1]=n,a[n]=n;
	lst1[0]=1,lst2[n+1]=n;
	for (int i=1;i<=n;++i){
		if (a[i]==a[i-1]) lst1[i]=lst1[i-1];
		else lst1[i]=i;
		if (a[i]!=a[i-1]) c[i]=a[i-1],flg[c[i]]=1,l[a[i-1]]=i,r[a[i-1]]=i;
		if (i==n) break;
		if (a[i]!=a[i+1]){//这个点是最后一个了 
			for (int j=a[i];j<a[i+1];++j){
				r[j]=min(r[j],i);
			}
		}
	}
	for (int i=n;i>=1;--i){
		if (b[i]==b[i+1]) lst2[i]=lst2[i+1];
		else lst2[i]=i;
		if (b[i]!=b[i+1]) c[i]=b[i+1],flg[c[i]]=1,l[b[i+1]]=i,r[b[i+1]]=i;
		if (i==1) break;
		if (b[i]!=b[i-1]){//这个点是最左边的了 
			for (int j=b[i];j<b[i-1];++j){
				l[j]=max(l[j],i);
			}
		}
	}
	for (int i=0;i<n;++i) qry[l[i]].emplace_back(r[i],i);
	priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> q;
	vector<int> ans;
	for (int i=1;i<=n;++i){
		for (auto &p:qry[i]){
			q.emplace(p);
		}
		ans.emplace_back(q.top().second);
		q.pop();
	}
//	for (int i=1;i<=n;++i) cout<<a[i]<<" ";cout<<"\n";
//	for (int i=1;i<=n;++i) cout<<b[i]<<" ";cout<<"\n";
	return ans;
}
//mama，我会T1了！！！ 
/*
找0不用单独找
直接从后向前遍历（每次查前缀） 
如果遇到了一个异或为0，那么下一位一定是0
这个时候立刻转换查询方式，改为查后缀 
第一次做交互题
应该不用freopen吧
*/