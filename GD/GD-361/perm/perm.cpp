#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int C,a[30005];
bool b[30005];
vector<int> v;
void init(int c, int t) {
	C=c;
    return;
}
std::vector<int> perm(int n) {
	v.clear();
	for(int i=0;i<n;i++){
		b[i]=0;
		a[i]=-1;
	}
	if(C==11||C==12){
		int x,lst=n,L=0;//lst:上一个数填的值，L:当前填到第几个数 
		while(L<n-1){
			x=query(L+1,n-1);
			if(x<lst){
				v.push_back(x);
				lst=x;
				b[x]=1;
			}else{
				break;
			}
			L++;
		}
		for(int i=0;i<n;i++){
			if(!b[i])v.push_back(i);
		}
	}
	if(C==9||C==10){
		a[0]=0;
		int x,lst=1,id=0;//lst:上一次有效询问的值，id: 上一次有效询问的编号 
		b[0]=1;
		for(int i=1;i<=n-1;i++){
			x=query(0,i);
			if(x!=lst){
				a[i]=lst;
				b[lst]=1;
				lst++;
				for(int j=id+1;j<i&&lst<x;j++,lst++){
					a[j]=lst;
					b[lst]=1;
				}
				id=i;
			}
		}
		for(int i=1,j=1;i<=n-1&&j<=n-1;){
			while(a[i]!=-1)i++;
			while(b[j]==1)j++;
			a[i]=j;
			j++;
		}
		for(int i=0;i<=n-1;i++)v.push_back(a[i]);
	}
    return v;
}
