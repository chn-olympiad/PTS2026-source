#include<bits/stdc++.h>
#include "perm.h"
#define N 30005
void init(int c,int t){
	return;
}
int m,rs[N],ls[N],p[N],pi,cnt,cnt1,cnt2;
int Q(int l,int r){
	if(l==1&&r==m)return m;
	return query(l-1,r-1);
}
struct dy{
	int l,r,s;
}a[N];
bool cmp(const dy &x,const dy &y){
	return x.l<y.l;
}
std::priority_queue<std::pair<int,int> >q;
void cg(){
	while(cnt1<m&&rs[cnt1]==rs[cnt1+1])++cnt1;
	while(cnt2>1&&ls[cnt2]==ls[cnt2-1])--cnt2;
}
std::vector<int> perm(int n){
	m=n;
	for(int i=n;i;--i){
		rs[i]=Q(1,i);
		if(rs[i]==0){
			pi=i+1;
			break;
		}
		if(i==1){
			pi=i;
			break;
		}
	}
	for(int i=1;i<=pi;++i){
		ls[i]=Q(i,n);
	}
	cnt=0,a[++cnt]={pi,pi,0},cnt1=pi,cnt2=pi;
	int L=pi,R=pi;
	cg();
	while(cnt1<n||cnt2>1){
//		printf("%d %d\n",cnt1,cnt2);
		if(cnt1==n||(cnt2!=1&&ls[cnt2]<rs[cnt1])){
//			printf(" +%d %d %d\n",cnt2-1,ls[cnt2-1],ls[cnt2]);
			a[++cnt]={cnt2-1,cnt2-1,ls[cnt2]},L=cnt2-1;
			for(int i=ls[cnt2]+1;i<=std::min(ls[cnt2-1]-1,rs[cnt1]-1);++i)a[++cnt]={L,R,i};
			--cnt2;
		}
		else{
//			printf(" -%d %d %d\n",cnt1+1,rs[cnt1+1],rs[cnt1]);
			a[++cnt]={cnt1+1,cnt1+1,rs[cnt1]},R=cnt1+1;
			for(int i=rs[cnt1]+1;i<=std::min(rs[cnt1+1]-1,ls[cnt2]-1);++i)a[++cnt]={L,R,i};
			++cnt1;
		}
		cg();
	}
//	for(int i=1;i<=cnt;++i)printf("%d %d %d\n",a[i].s,a[i].l,a[i].r);
	std::sort(a+1,a+cnt+1,cmp),cnt=1;
	std::vector<int>ans;
	for(int i=1;i<=n;++i){
		while(cnt<=n&&a[cnt].l==i)q.push({-a[cnt].r,a[cnt].s}),++cnt;
		ans.push_back(q.top().second),q.pop();
	}
	return ans;
}