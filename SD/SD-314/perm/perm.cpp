#include<bits/stdc++.h>
#include "perm.h"
#define ll long long
#define endl '\n'
#define up(i,j,k,l) for(int i=j;i<=k;i+=l)
#define down(i,j,k,l) for(int i=j;i>=k;i-=l)
using namespace std;
const int N=3e5+10;
bool vs[N];
int ct[N];
int p[N];
void qr(int l,int r,int w)
{
	int val,t;
	val=query(l,r);
	t=val;
	val=ct[val];
	while(vs[val]){
		val++;
	}
	vs[val]=true;
	ct[t]=val+1;	
	p[w]=val;
	return;
}
void init(int c,int t)
{
	return;
}
vector<int> perm(int n)
{
	cin>>n;
	up(i,0,n-1,1){
		ct[i]=i;
		vs[i]=false;
		p[i]=0;
	}
	int l=0,r=n-1,val,t;
	while((n%2==0 && l<=r-1) || (n%2==1 && l<=r)){
		if(l!=r){
			qr(l,r-1,r);
			qr(l+1,r,l);			
		}
		else{
			qr(l,l,l);
		}
		l++;
		r--;
	}
	vector<int> ans;
	up(i,0,n-1,1){
		ans.push_back(p[i]);
	}
	return ans;
}

