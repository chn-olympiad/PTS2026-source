#include "perm.h"
#include<bits/stdc++.h>
//#define int long long
using namespace std;
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n){
//	int l=0,r=n;
	vector<int>a(n),p(n);
	queue<int>q;while(!q.empty())q.pop();
	//先把0找出来
	int l=0,r=n-1,c=1,lr=n,lc=n;
	while(l!=r){
		int mid=(l+r)>>1;
//		cout<<"l:"<<l<<" r:"<<r<<'\n';
		if(query(l,mid)!=0) r=mid;
		else l=mid+1;
	}
	p[0]=l;
//	cout<<111<<'\n';
	for(int i=1;i<=n-1;i++){
//		cout<<"i:"<<i<<'\n';
		if(c>i){
			//也就是我要的值已经在现在的区间里面了
//			cout<<"i:"<<i<<'\n';
			p[i]=q.front();q.pop();
			continue;
		}else{
			//在左边
			if((l!=0)&&(r==n-1||(lr==r&&lc>i)||(((lc=query(0,r))>i)))){
				lr=r;
				while(1){
					l--;
					c=query(l,r);
//					cout<<"c:"<<c<<'\n';
					if(c>i){
						p[i]=l;
						break;
					}else{
						q.push(l);
					}
				}
			}else{
				lr=r;
				while(1){
					r++;
					c=query(l,r);
					if(c>i){
						p[i]=r;
						break;
					}else{
						q.push(r);
					}
				}
			}
		}
	}
	for(int i=0;i<=n-1;i++) a[p[i]]=i;
//	for(int i=0;i<=n-1;i++) cout<<a[i]<<' ';cout<<'\n';
	return a;
}


/*
函数式交互
没写过啊
为啥编译不起啊
*/