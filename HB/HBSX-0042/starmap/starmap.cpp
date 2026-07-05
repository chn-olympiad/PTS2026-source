#include<bits/stdc++.h>
using namespace std;
long long n,m,l,r,k,opt;
long long a[1000050];
struct tree{
	long long l,r,flag,sum;
}t[4000050];
void build(long long x,long long l,long long r){
	t[x].l=l; t[x].r=r; 
	if(l==r){
		t[x].sum=a[l]; return
	}
}
int main()
{ 
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++){
		cin>>opt>>l>>r;
		if(opt==1){
			cin>>k; change(1,l,r,k);
		}
		if(opt==2){
			cout<<query(1,l,r);
		}
	}
	return 0;
}
