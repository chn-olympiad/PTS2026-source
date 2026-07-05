#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int n;
int C;
void init(int c, int t) {
	C=c;
    return;
}

//std::vector<int> perm(int n) {
//	vector<int>p(n);
//	
//	int l,r;
//	for(int i=0;i<n;i++){
//		if(query(i,i)){
//			l=r=i;
//			break;
//		}
//	}
//	
//	for(int i=1;i<n;i++){
//		if(query(l,n-1)>=i){
//			
//		}else if(query(0,r)>=i){
//			
//		}else{
//			for(int j=l+1;j<r;j++){
//				if(!p[j]){
//					p[j]=i;
//					break;
//				}
//			}
//		}
//	}
//	return p;
//}
//std::vector<int> perm(int n) {
//    query(0, 3);
//    query(3, 4);
//    query(1, 5);
//    query(3, 5);
//    return std::vector<int>{4, 2, 5, 3, 0, 1};
//}
unordered_map<int,map<int,int>>mp;
int Q(int l,int r){
	if(mp[l].count(r))return mp[l][r];
//	cout<<l<<' '<<r<<endl;
	return mp[l][r]=query(l,r);
}
int use[30010];
int u[11];
//vector<int>r;
int askk(vector<int> w) {
    vector<int> s(n);
    for (int x: w) s[x] = 1;
    for (int i = 0; i < n; i++)if (!s[i]) return i;
    return n;
}
int OK=0;
void dfs(int x,vector<int>&R){
	if(OK)return;
	if(x==n+1){
		for (int l = 0; l < n; l++){
			for (int r = l; r < n; r++) {
                int resp = Q(l,r);
                int resq = askk(std::vector<int>(R.begin() + l, R.begin() + r + 1));
//                cout<<l<<' '<<r<<' '<<resp<<' '<<resq<<endl;
                if (resp!=resq) {
                	return;
                }
            }
		}
        OK=1;
//    cout<<"------"<<endl;
//		for(int i=0;i<n;i++)cout<<R[i]<<' ';
//		cout<<endl;
		return; 
	}
	for(int i=0;i<n;i++){
		if(!u[i]){
//			cout<<i<<endl;
			u[i]=1;
			R[x-1]=i;
			dfs(x+1,R);
			u[i]=0;
			if(OK)return;
		}
	}
}
int ok[30010],ne[30010];
std::vector<int> perm(int N) {
	n=N;
	mp.clear();
	vector<int>p(n);
	for(int i=0;i<n;i++)use[i]=ok[i]=0;
	for(int i=0;i<n;i++)ne[i]=i+1;
	if(C==9||C==10){
		p[0]=0;
		int l=1;
		for(int i=1;i<n;i++){
			p[i]=1e9;
			int q=Q(0,i);
			if(q!=l){
				p[i]=l;
//				cout<<i<<' '<<l<<endl;
				int qq=q-1;
				for(int j=i-1;j>=0&&qq>l;j--){
					if(qq==l)break;
					if(p[j]==1e9){
//						cout<<i<<' '<<q<<' '<<qq<<endl;
						p[j]=qq;
						qq--;
					}
				}
			}
			l=q;
		}
		for(int i=0;i<n;i++){
			if(p[i]<n)use[p[i]]=1;
//			cout<<p[i]<<' ';
		}
		int ff=0;
		for(int i=0;i<n;i++){
			if(p[i]==1e9){
				for(int j=ff;j<n;j++){
					if(!use[j]){
						p[i]=j;
						use[j]=1;
						ff=j+1;
						break;
					}
				}
			}
		}
//		cout<<endl;
		return p;
	}
//	cout<<"****"<<endl;
	if(n<=10&&C!=0){
		OK=0;
//		cout<<"-----"<<endl;
		dfs(1,p);
//		for(int i=0;i<p;i++)cout<<p[i]<<' ';
//		cout<<OK<<endl;
		return p;
	}
	p[0]=Q(1,n-1);
	p[n-1]=Q(0,n-2);
	ok[0]=ok[n-1]=1;
	use[p[0]]=use[p[n-1]]=1;
	mp[1][n-2]=min(p[0],p[n-1]);
	int l=0,r=n-1;
	while(l<r){
//		int L=p[l],R=p[r];
		int L=Q(l,r-1),R=Q(l+1,r);
		int now=Q(l,r);
		if(L<R){
			int ll=Q(l+1,r);
//			cout<<l<<' '<<r<<' '<<ll<<endl;
			if(ll<now)p[l]=ll,ok[l]=1;
			else p[l]=ll;
			l++;
		}else{
			int rr=Q(l,r-1);
			if(rr<now)p[r]=rr,ok[r]=1;
			else p[r]=rr;
			r--;
		}
	}
	
	for(int i=0;i<n;i++){
		if(ok[i]&&p[i]<n)use[p[i]]=1;
	}
	int ff=0;
	for(int i=0;i<n;i++){
		if(!ok[i]){
			int k=0;
			for(int j=p[i];j<n;j=ne[j]){
//				cout<<j<<endl;
				if(!use[j]){
					p[i]=j;
					use[j]=1;
					ff=j+1;
					k=j;
					break;
				}else{
					ne[j-1]=ne[j+1];
				}
				
			}
			for(int j=p[i];j<k;j=ne[j]){
				ne[j]=k;
			}
		}
//		cout<<p[i]<<' ';
	}
//	cout<<endl;
//	cout<<"-----"<<endl;
	
	return p;
}
/*
"C:\Program Files (x86)\Dev-Cpp\MinGW64\bin\g++.exe" D:\work\grader.cpp D:\work\perm.cpp -o perm -std=gnu++14 -O2 -static

perm
0 1
6
4 2 3 5 0 1

con+Z
记得 con+s！ 
还好平时经常上课摸鱼，不然今天写不出命令行 

这道题的问题可以转化成有很多区间，需要满足一段区间拥有 0-q-1 且没有 q 
然后这是一个排列 
乱想一下，先找到 0，就是一位一位找，找到之后就找 1 
然后我们就确定 01 了 
看下一个，如果在 01 中间，就随便放了，不会影响答案，如果在外面，就也能确定 
然后加上二分可能就行了 
写出来看看 

换一种思路，先查询 1,n-1 和 0,n-2 
然后能确定首尾两个 
接着，比他们都大的元素直接随便放了 
然后对于更小的那个元素，可以缩小范围 
65420713
6axxxxx3
对于 a 这个位置，判断 a,n-1 和 a+1,n-1 
如果，相同，这个位置就是比首尾都大，否则变小，这个位置就是 a+1,n-1 
然后继续缩小区间进行计算 


*/