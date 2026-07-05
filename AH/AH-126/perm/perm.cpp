#include<iostream>
#include<vector>
#include "perm.h"
using namespace std;
int C,T;
void init(int c,int t){
	C=c;
	T=t;
	return;
}
std::vector<int> perm(int n){
	int d=query(1,n-1);
	vector<int> a;
	vector<int> t;
	vector<int> shu;
	vector<int> d2;
	vector<int> vis;
	int cnt=0;
	if(d==0){
		a[0]=0;
		int d1=1;
		for(int i=1;i<=n;i++){
			d=query(0,i);
			if(d!=d1){
				t[++cnt]=i;
				shu[cnt]=d1;
				d2[cnt]=d;
				a[i]=d1;
				vis[d1]=1;
				d1=d;
			}
		}
		for(int i=1;i<=cnt;i++){
			if(d2[i]-1==t[i]){
				int t1=2;
				for(int j=1;j<=t[i];j++){
					if(a[j]!=0){
						continue;
					}
					while(vis[t1]==1){
						t1++;
					}
					a[j]=t1;
					vis[t1]=1;
				}
			}
		}
		return std::vector< int >(a.begin(),a.begin()+n);
	}
}
