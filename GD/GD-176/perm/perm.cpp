#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
void init(int c,int t){return;}
vector<int>perm(int n){
	int i,j,k=n-1;
	vector<int>p(n,-1),l(n,0),r(n,0);
	vector<bool>f(n,0);
	struct T{int x,y,z;};
	vector<T>v;
	l[n-1]=r[0]=n;
	for(i=0;i<n-1;i++){
		l[i]=query(i+1,n-1);
		if(!i)p[i]=l[i];
		else if(l[i]!=l[i-1])p[i]=l[i];
		if(!p[i])goto g;
	}
	p[n-1]=0;
	g:;
	for(i=n-1;i;i--){
		if(!p[i]){
			r[i]=0;
			break;
		}
		r[i]=query(0,i-1);
		if(i==n-1)p[i]=r[i];
		else if(r[i]!=r[i+1])p[i]=r[i];
	}
	for(i=0;i<n;i++){
		if(~p[i])f[p[i]]=1;
		else{
			for(j=i;j<n&&p[j]==-1;j++);
			v.push_back({i,j-1,max(i?p[i-1]:0,j<n?p[j]:0)});
			i=j-1;
		}
	}
	sort(v.begin(),v.end(),[](T a,T b){return a.z>b.z;});
	for(auto i:v){
		for(j=i.x;j<=i.y;j++){
			while(f[k])k--;
			p[j]=k--;
		}
	}
	return p;
}
