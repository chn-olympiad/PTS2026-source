#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+10;
int L,R,l,r,mid,qwq,a[N],cnt,z;
unordered_map<int,int> v[N];
vector<int> vec;
void init(int c,int t){
    return;
}
int find(int x,int y,int n){
//	if(x>y||x<0||y>=n) cout<<"666"<<endl,exit(0);
	if(v[x][y]==-1) v[x][y]=query(x,y),++cnt;
//	cout<<cnt<<':'<<x<<' '<<y<<' '<<v[x][y]<<endl;
	return v[x][y];
}
vector<int> perm(int n){
	while(!vec.empty()) vec.pop_back();
	for(int i=0;i<n;i++){
		a[i]=0;
		for(int j=0;j+i<n;j++) v[j][j+i]=-1;
	}
	v[0][n-1]=n;
    for(l=0,r=n-1,mid=(l+r)>>1;l<r;mid=(l+r)>>1) find(l,mid,n)?r=mid:l=mid+1;
    z=L=R=mid,qwq=1;
    while(qwq<n&&(L!=0||R!=n-1)){
//			cout<<L<<' '<<R<<' '<<qwq<<endl;
		if(find(0,R,n)>qwq){
			for(l=0,r=L-1,mid=(l+r)>>1;l<r;mid=((l+r+1)>>1)) find(mid,R,n)>qwq?l=mid:r=mid-1;
			L=mid;
//			cout<<L<<' '<<R<<' '<<mid<<' '<<qwq<<endl;
			for(int i=L,j=find(L,R,n);i<=R&&qwq<j;i++) if(!a[i]&&i!=z) a[i]=qwq,qwq++;
		}
		else{
			for(l=R+1,r=n,mid=(l+r)>>1;l<r;mid=(l+r)>>1) find(L,mid,n)>qwq?r=mid:l=mid+1;
			R=mid;
//			cout<<L<<' '<<R<<' '<<mid<<' '<<qwq<<endl;
			for(int i=R,j=find(L,R,n);i>=L&&qwq<j;i--) if(!a[i]&&i!=z) a[i]=qwq,qwq++;
		}
	}
	for(int i=0,j=n;qwq<j;i++) if(!a[i]&&i!=z) a[i]=qwq,qwq++;
	for(int i=0;i<n;i++) /*cout<<a[i]<<' ',*/vec.push_back(a[i]);
//	cout<<endl;
    return vec;
}
