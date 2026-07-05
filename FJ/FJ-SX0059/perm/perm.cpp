#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
typedef pair<int,int> PII;
void init(int c,int t){
	return ;
}
inline int Query(int l,int r){//printf("%d %d\n",l,r);
	return l<=r?query(l-1,r-1):query(r-1,l-1);
}
inline PII askl(int p,int L,int R,int t){//printf("L: %d %d %d %d\n",p,L,R,t);
	if(L>R)return PII(-1,-1);
	int l=L,r=R,mid,ans=-1,ansn=-1,res;
	while(l<=r)mid=l+r>>1,(res=Query(p,mid))>t?ans=mid,ansn=res,r=mid-1:l=mid+1;//,printf("> %d %d %d %d\n",l,r,mid,res);
	return PII(ans,ansn);
}
inline PII askr(int p,int L,int R,int t){//printf("R: %d %d %d %d\n",p,L,R,t);
	if(L>R)return PII(-1,-1);
	int l=L,r=R,mid,ans=-1,ansn=-1,res;
	while(l<=r)mid=l+r>>1,(res=Query(mid,p))>t?ans=mid,ansn=res,l=mid+1:r=mid-1;//,printf("> %d %d %d %d\n",l,r,mid,res);
	return PII(ans,ansn);
}
const int N=3e4+10;
int sl[N],sr[N],nm[N],m;
int fa[N],vis[N];
inline int find(int x){return fa[x]==x?x:fa[x]=find(fa[x]);}
vector<int> perm(int n){
	vector<int> a(n);
	for(int i=1;i<=n;++i)fa[i]=i,vis[i-1]=0;
	PII t=askl(1,1,n,0);int res=0;
	m=1,sl[m]=sr[m]=t.first,res=nm[m]=1,a[sr[m]-1]=0,fa[sr[m]]=sr[m]+1,vis[0]=1;
//	printf("%d %d %d\n",sl[m],sr[m],res);
	while(res<n){
		t=askl(sl[m],sr[m]+1,n,res);
		if(t.first!=-1)++m,sl[m]=sl[m-1],sr[m]=t.first,nm[m]=t.second,a[sr[m]-1]=res,fa[sr[m]]=sr[m]+1,vis[res]=1;
		else{
			t=askr(sr[m],1,sl[m]-1,res),
			++m,sl[m]=t.first,sr[m]=sr[m-1],nm[m]=t.second,a[sl[m]-1]=res,fa[sl[m]]=sl[m]+1,vis[res]=1;
		}
		res=t.second;//printf("%d %d %d\n",sl[m],sr[m],res);
	}//puts("2");
	for(int i=0,j=1,p;i<n;++i)if(!vis[i]){
		while(i>=nm[j]&&j<m)++j;
		p=find(sl[j]),fa[p]=p+1,a[p-1]=i;//printf("%d\n",p);
	}
//	for(int i:a)printf("%d ",i);puts("");
	return a;
}
/*
10:07 40~100 pts
给的什么逆天judge
*/