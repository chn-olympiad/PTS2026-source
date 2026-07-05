#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+5;
void init(int c,int t){
	return;
}
int crl[N],crr[N],qjl[N],fa[N],ans[N],m;
int getfa(int x){return fa[x]==x?x:fa[x]=getfa(fa[x]);}
void charu(int x,int v){
	int xp=getfa(x);
	ans[xp]=v,fa[xp]=getfa(xp+1);
}
std::vector<int> perm(int n){
	int X,Y,L,R;m=0;
	for(int i=0;i<n;i++)fa[i]=i;
	X=query(1,n-1),Y=query(0,n-2),L=0,R=n-1;
	charu(L,X),charu(R,Y);
	crl[++m]=max(X,Y)+1,crr[m]=n-1,qjl[m]=L;
	while(max(X,Y)>1){
		if(X<Y){
			int lst=Y;
			while(1){
				R--;
				int x=query(L,R-1);
				if(x!=lst){
					crl[++m]=max(X,x)+1,crr[m]=crl[m-1]-2,qjl[m]=L,charu(R,x),Y=x;
					break;
				}
			}
		}
		else{
			int lst=X;
			while(1){
				L++;
				int x=query(L+1,R);
				if(x!=lst){
					crl[++m]=max(Y,x)+1,crr[m]=crl[m-1]-2,qjl[m]=L,charu(L,x),X=x;
					break;
				}
			}
		}
	}
	while(m){
		for(int i=crl[m];i<=crr[m];i++)
			charu(qjl[m],i);
		m--;
	}
	std::vector<int>as;
	for(int i=0;i<n;i++)as.push_back(ans[i]);
	return as;
}
