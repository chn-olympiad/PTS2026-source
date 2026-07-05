#include<bits/stdc++.h>
using namespace std;
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	return 0;
}
/*
int t[N],lz[N<<16],rz[N<<16],k;
int build(int l,int r){
	int tr=++k;
	if(l==r)return tr;
	int mid=l+r>>1; 
	lz[tr]=build(l,mid),rz[tr]=build(mid+1,r);
	return tr;
}
int add(int p,int l,int r,int x,int y){
	int tr=++k,mid=l+r>>1;
	
}
*/
