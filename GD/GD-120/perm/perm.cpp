#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef long long ll;
const int N=3e4+3;
int C,T,n,a[N],b[N],t[N],q[13][13];
int mex(int l,int r){
	for(int i=l;i<=r;i++) t[a[i]]++;
	int ans=0;for(int x=0;x<=n;x++) if(!t[x]){ans=x;break;}
	for(int i=l;i<=r;i++) t[a[i]]--;
	return ans;
}
void init(int c,int t){C=c,T=t;}
bool check(){
	for(int i=0;i<n;i++) for(int j=i+1;j<n;j++) if(mex(i,j)!=q[i][j]) return 0;
	return 1;
}
vector<int> ans;
void print(){ans.clear();for(int i=0;i<n;i++) ans.push_back(a[i]);}
std::vector<int> perm(int n){
	::n=n; 
    if(n<=10){
    	for(int i=0;i<n;i++) for(int j=i+1;j<n;j++) q[i][j]=query(i,j);
		iota(a,a+n,0);
		do{
			if(check()){
				ans.clear();
				for(int i=0;i<n;i++) ans.push_back(a[i]);
				print();return ans; 
			}
		}while(next_permutation(a,a+n));
	}else if(C==9 || C==10){
		for(int i=0;i<n;i++) b[i]=query(0,i),a[i]=0;
		int pos=1;
		for(int i=1;i<n;i++) if(b[i]!=b[i-1]){
			a[i]=b[i-1];
			for(int v=b[i]-1;v>a[i];v--){
				while(pos<n && a[pos]) pos++;
				a[pos++]=v;
			}
		}
		print();return ans;
	}
	return ans;
}
