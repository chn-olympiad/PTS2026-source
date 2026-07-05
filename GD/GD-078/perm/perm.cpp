#include"perm.h"
#include<iostream>
#include<cstring>
#include<algorithm>
#include<vector>
using namespace std;
const int maxn=2e5+5;
int n,m;
int a[maxn],b[maxn],p[maxn],c[maxn],pcnt;
int __qq(int l,int r){return query(l-1,r-1);}
vector<int>perm(int _n){
	n=_n;pcnt=0;
	b[1]=a[1]=__qq(2,n);
	b[n]=a[n]=__qq(1,n-1);
	int i=1,j=n;
	while(i+1<j){
		if(b[i]<b[j]){
			j--;b[j]=a[j]=__qq(i,j-1);
			if(b[j+1]==b[j])a[j]=n+1,p[++pcnt]=j;
		}
		else{
			i++;a[i]=b[i]=__qq(i+1,j);
			if(b[i-1]==b[i])a[i]=n+1,p[++pcnt]=i;
		}
	}
	for(int i=1;i<=n;i++)c[i]=0;
	for(int i=1;i<=n;i++)c[a[i]]=1;
	for(int i=1;i<=n;i++){
		if(c[i]==0)a[p[pcnt--]]=i;
	}
	vector<int>ans;
	for(int i=1;i<=n;i++)ans.push_back(a[i]);
	return ans;
}
void init(int c,int t){
	;
}
