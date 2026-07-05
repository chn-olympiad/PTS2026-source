/*sto_stO 永远铭记__丁浩文__史诗级大帅哥 Orz_orz*/
#include <bits/stdc++.h>
#include "perm.h"

/*
已知数字越多越好
有些数字只能求出其范围
设当前已知数字最左和最右的位置为nl,nr
[nl,nr]的mex为ne 
待确定的为ne。
可以通过询问[1,nr],[nl,n]来确定ne是在右或者左 
以右为例
确定左端点为nl，二分出右边第一个mex(设为me)不为ne的位置r
则r为ne
(ne,me-1]的数，其范围为(nl,r).
则可以以nlogn的复杂度求出所有数字的范围。
数字在范围内可以任取位置

数字与位置构成了二分图 
线段树优化建图，跑网络流
树边容量为无穷大， 
源点边和汇点边容量为1
dfs出每个点的位置 
*/

/*####################################*/
//long long query(long long l,long long r){
//	write(l,0),write(r,1);
//	long long mex=read();
//	return mex;
//}
//vector<long long>debug;
/*####################################*/

const long long NN=2e5+9;
const long long INF=2e18+9;
long long C,T;
long long N;
long long s,t;

//solve
struct NUM{
	long long l,r;//范围 
}num[NN*10];
long long nl,nr;
long long ne;//下一个待确定的数 
void solve_0(){//确定0的位置 
	nl=0,nr=N-1;
	while(nl<nr){
		long long mid=(nl+nr)/2;
		if(query(0,mid)>0){
			nr=mid;
		}else{
			nl=mid+1;
		}
	}
	num[ne].l=nl,num[ne].r=nr;
	ne=1;
}
void solve_left(){//向左二分 
	long long l=0,r=nl-1;
	while(l<r){
		long long mid=(l+r+1)/2;
		if(query(mid,nr)>ne){
			l=mid;
		}else{
			r=mid-1;
		}
	}
	nl=l;
	long long me=query(nl,nr);
	num[ne].l=l,num[ne].r=r;
	if(nl+1<nr-1){
		for(long long i=ne+1;i<me;i++){
			num[i].l=nl+1,num[i].r=nr-1;
		}
	}
	ne=me;
}
void solve_right(){//向右二分 
	long long l=nr+1,r=N-1;
	while(l<r){
		long long mid=(l+r)/2;
		if(query(nl,mid)>ne){
			r=mid;
		}else{
			l=mid+1;
		}
	}
	nr=r;
	long long me=query(nl,nr);
	num[ne].l=l,num[ne].r=r;
	if(nl+1<nr-1){
		for(long long i=ne+1;i<me;i++){
			num[i].l=nl+1,num[i].r=nr-1;
		}
	}
	ne=me; 
}
void solve(){
	solve_0();
	while(ne<N){
		if(nl>0&&query(0,nr)>ne)solve_left();
		else solve_right();
	}
}
//链式前向星 
struct LIAN{
	long long to,ne;
	long long w;//剩余容量 
	bool tr;//是否为正向树边 或者正向数字边 
}lian[NN*10];
long long h[NN*10],lcnt=1;
long long head[NN*10]; 
void add(long long u,long long v,long long w,bool bo){
	lian[++lcnt].to=v,lian[lcnt].ne=h[u],lian[lcnt].w=w,h[u]=lcnt;lian[lcnt].tr=bo;
//	if(u==4&&v==14)cout<<w<<endl;
//	if(v==t)debug.push_back(lcnt);
	lian[++lcnt].to=u,lian[lcnt].ne=h[v],lian[lcnt].w=0,h[v]=lcnt;
}
//线段树优化建图
/*
源点0 
数字i对应点i+1；
线段树和位置动态开点；
代码中位置下标从1开始
题目中位置下标从0开始 
汇点为最后一个点 
*/ 
struct TREE{
	long long ls,rs;
	long long l,r; 
}tr[NN*10];
long long tcnt,root;
void tr_pu(long long id){
	add(id,tr[id].ls,INF,1);
	add(id,tr[id].rs,INF,1);
//	cout<<id<<' '<<tr[id].ls<<' '<<tr[id].rs<<endl;
}
void tr_build1(long long &id,long long l,long long r){
	if(!id)id=++tcnt;
	tr[id].l=l,tr[id].r=r;
//	cout<<id<<' '<<l<<' '<<r<<endl;
	if(l==r)return;
	long long mid=(l+r)/2;
	tr_build1(tr[id].ls,l,mid),tr_build1(tr[id].rs,mid+1,r);
	tr_pu(id);
} 
void tr_add(long long id,long long l,long long r,long long ql,long long qr,long long p){
	if(ql>r||l>qr)return;
	if(ql<=l&&r<=qr){
		add(p,id,INF,1);
//		cout<<p<<' '<<id<<endl;
		return;
	}
	long long mid=(l+r)/2;
	tr_add(tr[id].ls,l,mid,ql,qr,p),tr_add(tr[id].rs,mid+1,r,ql,qr,p);
}
void tr_build2(long long id,long long l,long long r){
	if(l==r){
		add(id,t,1,0);
		return;
	}
	long long mid=(l+r)/2;
	tr_build2(tr[id].ls,l,mid),tr_build2(tr[id].rs,mid+1,r);
}
//建图
void build(){
	s=0;
	for(long long i=1;i<=N;i++){//将数字与源点连边 
		add(s,i,1,0);
	}
	tcnt=N;
	tr_build1(root,1,N);//建立线段树 
	for(long long i=0;i<N;i++){//将数字与线段树连边 
		tr_add(root,1,N,num[i].l+1,num[i].r+1,i+1);
	}
	t=++tcnt;
	tr_build2(root,1,N);//将叶子与汇点连边 
} 
//网络流dinic
long long dis[NN*10];
bool dinic_bfs(){
	std::queue<long long>q;
	for(long long i=s;i<=t;i++)dis[i]=INF;
	dis[s]=0;
	q.push(s);
	while(q.size()){
		long long now=q.front();
		q.pop();
		head[now]=h[now];
		for(long long i=h[now];i;i=lian[i].ne){
			long long to=lian[i].to;
			if(lian[i].w&&dis[to]==INF){
				dis[to]=dis[now]+1;
				head[to]=h[to];
				q.push(to);
				if(to==t)return 1;
			}
		}
	} 
	return 0;
} 
long long dinic_dfs(long long now,long long in){
//	cout<<"dhw";
	if(now==t)return in;
	long long out=0;
	for(long long i=head[now];i;i=lian[i].ne){
		head[now]=i;
		long long to=lian[i].to;
		if(lian[i].w&&dis[to]==dis[now]+1){
			long long k=dinic_dfs(to,std::min(lian[i].w,in));
			if(k==0)dis[to]=INF;
			in-=k;
			lian[i].w-=k;
			lian[i^1].w+=k;
			out+=k;
			if(in==0){
				return out;
			}
		}
	}
	return out;
}
void dinic(){
	long long res=0;
	while(dinic_bfs()){
		res+=dinic_dfs(s,INF);
	}
//	cout<<res<<endl;
}
//dfs统计出每个数字的位置 
long long calc(long long now){
//	cout<<"dhw";
	for(long long i=h[now];i;i=lian[i].ne){
		long long to=lian[i].to;
		if(lian[i].tr&&lian[i].w<INF){
			lian[i].w++;
			return calc(to);
		}
	}
	return tr[now].l;
}
//clear
void clear(){
	for(long long i=0;i<=std::max(lcnt,std::max(NN,t))+NN;i++){
		tr[i].l=tr[i].r=tr[i].ls=tr[i].rs=0;
		h[i]=0;
//		lian[i]={0,0,0,0};
		lian[i].to=lian[i].ne=lian[i].w=lian[i].tr=0;
		head[i]=0;
//		num[i]={0,0};
		num[i].l=num[i].r=0;
		dis[i]=0;
	}
	lcnt=1;
	tcnt=0;
	s=t=0;
	ne=0;
	root=0;
}
//debug
//void debug(){
//	for(long long i=0;i<=t;i++){
//		for(long long j=h[i];j;j=lian[j].ne){
//			long long to=lian[j].to;
//			cout<<i<<' '<<to<<' '<<lian[j].w<<' '<<lian[j].tr<<endl;
//		}
//	}
//}


void init(int c, int t){
	return;
} 
std::vector<int> perm(int n){
	N=n;
	std::vector<int>ans;
	solve();
	build();
	dinic();
//	debug();
	for(long long i=1;i<=N;i++){
		ans.push_back(0);
	}
	for(long long i=1;i<=N;i++){
		long long pos=calc(i);
		ans[pos-1]=i-1;
	}
//	debug();
//	for(long long i=0;i<debug.size();i++){
//		cout<<lian[debug[i]].w<<' ';
//	}
//	cout<<endl;
//for(long long i=0;i<N;i++){
//	cout<<num[i].l<<' '<<num[i].r<<endl; 
//}
	clear();
//	for(long long i=0;i<N;i++){
//		write(ans[i],0);
//	}
	return ans;
	
} 

/*######################################*/
//long long main(){
//	vector<long long>ans;
//	C=read(),T=read();
//	ans=perm(read());
//}
/*######################################*/
/*
0 1
6

4 2 3 5 0 1
0 1 2 3 4 5
4 2 3 5 0 1
4 2 5 3 0 1

0 2
0
0 4
1
0 3
0
0 4
1
4 5
2
0 5
6
2 5
2
1 5
4
1 5
4
0 5
6
0 5
6

0 1
6

0

1

0

1

2

6

2

4

4

6

6
*/
