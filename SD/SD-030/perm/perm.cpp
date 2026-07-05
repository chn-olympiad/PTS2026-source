#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=6e4+5;
int b[N];
bool fl1,fl2,fl3,vis[N],vis2[N];
void init(int c,int t){
	if(c==11||c==12) fl1=1; 
	if(c==9||c==10) fl2=1;
	if(c>=4&&c<=8) fl3=1;
	return;
}
vector<int> solve(int n){
	vector<int> a(n);
	int mn=1e9,i;
	for(i=0;i<n-1;i++){
		int x=query(i+1,n-1);
		if(mn>x){
			mn=x;
			a[i]=x;
			vis[x]=1;
		}
		else break;
	}
	for(;i<n-1;i++){
		int x=query(0,i-1);
		a[i]=x;
		vis[x]=1;
	}
	for(i=0;i<n;i++){
		if(vis[i]==0){
			a[n-1]=i;
			break;
		}
	}
	return a;
}
vector<int> solve2(int n){
	vector<int> a(n);
	int mn=1;
	for(int i=1;i<n;i++){
		int x=query(0,i);
		if(x!=mn){
			a[i]=mn;
			vis[i]=1;//第i个位置被占用 
			vis2[mn]=1;//mn这个数被占用 
			mn=x;
		}
	}
	mn=1;
	for(int i=1;i<n;i++){
		if(vis[i]==0){
			while(vis2[mn]) mn++;
			a[i]=mn;
			vis2[mn]=1;
		}
	}
	return a;
}
vector<int> solve3(int n){
	vector<int> a(n);
	int l,r,nn;
	for(int i=0;i<n;i++){
		int x=query(i,i);
		if(x==1){
			a[i]=0;
			vis[i]=1;
			vis2[0]=1;
			l=r=i;
			nn=x;
			break;
		}
	}
	while(l!=0||r!=n-1){
		bool fl=0;
//		cout<<l<<" "<<r<<'\n';
		for(int j=l-1;j>=0;j--){
			int x=query(j,r);
			if(x!=nn){
				a[j]=nn;
				vis[j]=1;//第i个位置被占用 
				vis2[nn]=1;//mn这个数被占用 
				int k=l;
				for(int i=0;i<nn;i++){//枚举数 
					if(vis2[i]==0){
						for(;k<=r;k++){//枚举位置 
							if(vis[k]==0){
								vis[k]=1;
								vis2[i]=1;
								a[k]=i;
								break;
							}
						}
					}
				}
				nn=x;
				l=j;
				fl=1;
//				cout<<nn<<" "<<j<<" "<<l<<" "<<r<<'\n'; 
				break;
			}
		}
		if(fl==1) continue;
		for(int j=r+1;j<n;j++){
			int x=query(l,j);
			if(x!=nn){
				a[j]=nn;
				vis[j]=1;//第i个位置被占用 
				vis2[nn]=1;//mn这个数被占用 
				int k=l;
				for(int i=0;i<nn;i++){//枚举数 
					if(vis2[i]==0){
						for(;k<=r;k++){//枚举位置 
							if(vis[k]==0){
								vis[k]=1;
								vis2[i]=1;
								a[k]=i;
								break;
							}
						}
					}
				}
				nn=x;
				r=j;
				break;
			}
		}
	}
	nn=0;
	for(int i=0;i<n;i++){
		if(vis[i]==0){
			while(vis2[nn]) nn++;
			a[i]=nn;
			vis2[nn]=1;
		}
	}
	return a;
}
int mex(int l,int r,int n){
	int mn=n;
	for(int i=0;i<l;i++) mn=min(mn,b[i]);
	for(int i=r+1;i<n;i++) mn=min(mn,b[i]);
	return mn;
}
vector<int> perm(int n){
	for(int i=0;i<n;i++) vis[i]=vis2[i]=0;
	if(fl1==1) return solve(n);
	if(fl2==1) return solve2(n);
	if(fl3==1) return solve3(n);
	vector<int> a(n);
	int q[105][105];
	for(int i=0;i<n;i++){
		for(int j=i;j<n;j++){
			q[i][j]=query(i,j);
		}
		b[i]=i;
	}
	do{
		bool fl=1;
		for(int i=0;i<n;i++){
			for(int j=i;j<n;j++){
				if(mex(i,j,n)!=q[i][j]){
					fl=0;
					break;
				}
			}
			if(fl==0) break;
		}
		if(fl==1){
			for(int i=0;i<n;i++) a[i]=b[i];
			break;
		}
	}while(next_permutation(b,b+n));
	return a;
}
