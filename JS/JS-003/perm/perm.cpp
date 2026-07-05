#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
int nn;
void init(int c,int t){
	return;
}
int Query(int l,int r){
	if(l==1 and r==nn)return nn;
	//cout << " ?? " << l << " " << r << endl;
	return query(l-1,r-1);
}
int a[100005];
int rec[100005],vis[100005],v[100005],id[100005];
int pre[100005],suf[100005];
bool cmp(int a,int b){return v[a]<v[b];}
vector<int>perm(int n){
	nn = n;
	if(n == 1){return {0};}
	for(int i = 0;i<=n;i++)a[i] = -1,vis[i] = 0;
	int l = 2;
	rec[1] = n;
	while(l<=n and (rec[l] = Query(l,n))!=0)++l;
	--l;
	//assert(l == n or rec[l+1] == 0);
	a[l] = 0;
	// 0:l
	for(int i = 0;i<=n;i++)pre[i] = n,suf[i] = 1;
	int lst = Query(1,l);
	pre[lst] = min(pre[lst],l);
	//1-lst need occupy in [1,l]
	for(int i = l+1;i<=n;i++){
		int x = Query(1,i);
		pre[x] = min(pre[x],i);
		if(x!=lst){
	//		cout << " >> " << i << " " << x << " " << lst << endl;
			a[i] = lst;
		}
		lst = x;
	}
	lst = rec[l];
	suf[lst] = max(suf[lst],l);
	for(int i = l-1;i>=1;i--){
		suf[rec[i]] = max(suf[rec[i]],i);
		if(rec[i]!=lst){
	//		cout << " >> " << i << " " << rec[i] << " " << lst << endl;
			a[i] = lst;
		}
		lst = rec[i];
	}
	for(int i = n-2;i>=0;i--)suf[i] = max(suf[i+1],suf[i]);
	for(int i = n-2;i>=0;i--)pre[i] = min(pre[i+1],pre[i]);
	//for(int i = 0;i<n;i++)cout << " " << suf[i] << " " << pre[i] << endl;
	//cout << " ??? " << query(14,70) << endl;
	int ll = 0;
	for(int i = 1;i<=n;i++)if(a[i]!=-1)vis[a[i]] = 1,v[i] = n+5;
	lst = ll;
	for(int i = ll-1;i>=1;i--){
		if(a[i]!=-1){
			for(int j = i+1;j<lst;j++)v[j] = a[i];
			lst = i;
		}
	}
	lst = ll;
	for(int i = ll+1;i<=n;i++){
		if(a[i]!=-1){
			for(int j = lst+1;j<i;j++)v[j] = a[i];
			lst = i;
		}
	}
	priority_queue<pair<int,int>,vector<pair<int,int> >,greater<pair<int,int> > >q;
	int nowl = -1,nowr = -1;
	for(int p = 0;p<n;p++){
		if(vis[p])continue;
		if(nowl == -1){
			nowl = suf[p],nowr = pre[p];
			for(int i = nowl;i<=nowr;i++)if(v[i]!=n+5)q.push({v[i],i});
		}else{
			while(nowl>suf[p]){
				--nowl;
				if(v[nowl]!=n+5)q.push({v[nowl],nowl});
			}
			while(nowr<pre[p]){
				++nowr;
				if(v[nowr]!=n+5)q.push({v[nowr],nowr});
			}
		}
	//	assert(q.size());
		auto e = q.top();q.pop();
	//	assert(p>e.first);
		a[e.second] = p;
		vis[p] = 1;
	}
	//for(int i = 0;i<n;i++)assert(vis[i]);

	//cout <<" >> " << ll << endl;
	//for(int i = 1;i<=n;i++)cout << a[i] << " ";cout << endl;
	//	for(int i = 1;i<=n;i++)assert(0<=a[i] and a[i]<n);
	vector<int>res;
	for(int i = 1;i<=n;i++)res.push_back(a[i]);
	return res;
}/*

g++ grader_T1.cpp perm.cpp -o perm -std=gnu++14 -O2 -static

g++ grader.cpp perm.cpp -o perm -std=gnu++14 -fsanitize=address,undefined
*/