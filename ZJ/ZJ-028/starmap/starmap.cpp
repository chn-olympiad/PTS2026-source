#include"starmap.h"
#include<bits/stdc++.h>
#define vec vector<int>
using namespace std;
const int _=505;
void init(int c,int t){return;}
int n,m,k,lim,s,i,j,g;bitset<_> a[_];
void Pkeq2(){
	report(n*(n-1)/2);
	for(i=1;i<n;i++)for(j=i+1;j<=n;j++)if(!a[i][j])invert(vec{i,j});
}
void Pkeq3(){
	for(s=m,i=1;i<=n;i++)s+=(n-1-(int)a[i].count())/2;
	report(s);
	while(m<s){
		for(g=1;g<=n;g++)if((int)a[g].count()<n-2)
			for(i=1;i<n;i++)if(i!=g&&!a[g][i])
				for(j=i+1;j<=n;j++)if(j!=g&&!a[g][j]){
					invert(vec{g,i,j});m+=(a[i][j]?1:3);
					a[g][i]=a[i][g]=a[g][j]=a[j][g]=1;
					a[i][j].flip();a[j][i].flip();break;
				}
	}
}
void starmap(int N,int M,int K,int P,vec U,vec V){
	memset(a,0,sizeof(a));
	n=N;m=M;k=K;lim=P;s=0;
	for(i=0;i<m;i++)a[U[i]][V[i]]=a[V[i]][U[i]]=1;
	if(k==2)Pkeq2();
	else if(k==3)Pkeq3();
	else report(m);
}