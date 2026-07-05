#include<bits/stdc++.h>
#include"perm.h"
namespace Kazemaru{
#define int long long
#define f(i,j,k) for(int i=j;i<=k;++i)
#define g(i,j,k) for(int i=j;i>=k;--i)
using namespace std;
int n,m,s,l;
const int N=2e5;
int a[N],c[N],v[N];
inline void read(int N){n=N;} 
inline int ask(int l,int r){return query(l-1,r-1);}
inline void main(){
	int l=1,r=n,x=n,y;m=s=0;
	f(i,0,n)v[i]=0,a[i]=n;
//	cout<<l<<" "<<r<<" | "<<x<<" | ";f(i,1,n)cout<<a[i]<<" ";cout<<endl;
	while(l<r){
		if(a[l]<a[r]){
			if(a[r]<n)x=a[r--];
			if(l==r)break;
			y=ask(l,r-1);
			if(y<x)a[r]=y;
			else c[++m]=r--;
		}else{
			if(a[l]<n)x=a[l++];
			if(l==r)break;
			y=ask(l+1,r);
			if(y<x)a[l]=y;
			else c[++m]=l++;
		}
//		cout<<l<<" "<<r<<" | "<<x<<" | ";f(i,1,n)cout<<a[i]<<" ";cout<<endl;
	}
	f(i,1,n)v[a[i]]=1;
	f(i,0,n-1)if(!v[i])a[c[m--]]=i;
//	f(i,0,n-1)cout<<v[i]<<" ";cout<<endl;
//	f(i,1,m)cout<<c[i]<<" ";cout<<endl;
//	f(i,1,n)cerr<<a[i]<<" ";cerr<<endl;
}
#undef int
#undef f
#undef g
}
void init(int c,int t){return;}
std::vector<int>perm(int n){
	Kazemaru::read(n);
	Kazemaru::main();
	std::vector<int>a;
	for(int i=1;i<=n;++i)a.push_back(Kazemaru::a[i]);
	return a;
}
