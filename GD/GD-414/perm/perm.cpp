#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N = 30010;
std::vector<int> RES;
int C,T;
int L,R,k,nn;
int ans[N];
int xL[N],xR[N],yL[N],yR[N];
std::queue <int> emp;

//int b[7];
/*int query(int l,int r){
	for(int i=0;i<nn;i++){
		bool tag=0;
		for(int j=l;j<=r;j++){
			if(b[j]==i) tag=1;
		}
		if(!tag) return i;
	}
	return nn;
}*/

int Query(int l,int r){
	//if(l<=0) while(1);
	return query(l-1,r-1);
}
int Find(int x){
	if(k>x) return 0;
	int t,res=0;
	t=Query(L,nn);
	if(t>x){
		//cout<<x<<' '<<1<<'\n';
		int l=R+1,r=nn;
		while(l<=r){
			int mid=(l+r)>>1;
			t=Query(L,mid);
			if(t>x) res=mid,r=mid-1;
			else l=mid+1;
		}
		//cout<<res<<'\n';
	}else{
		//cout<<x<<' '<<2<<'\n';
		int l=1,r=L-1;
		while(l<=r){
			int mid=(l+r+1)>>1;
			t=Query(mid,R);
			if(t>x) res=mid,l=mid+1;
			else r=mid-1;
		}
		//cout<<res<<'\n';
	}
	if(x==0) L=R=res;
	ans[res]=x;
	int nL=std::min(L,res);
	int nR=std::max(R,res);
	for(int i=nL;i<L;i++){
		if(ans[i]==-1) emp.push(i);
	}
	L=nL;
	for(int i=R+1;i<=nR;i++){
		if(ans[i]==-1) emp.push(i);
	}
	R=nR;
	k=Query(L,R);
	return res;
}

int Find0(int x){
	if(k>x) return 0;
	int t,res=0;
	t=Query(L,nn);
	if(t>x){
		//cout<<x<<' '<<1<<'\n';
		int l=max(R+1,yR[x]+1),r=min(nn,xR[x]);
		while(l<=r){
			int mid=(l+r)>>1;
			t=Query(L,mid);
			if(t>x){
				res=mid,r=mid-1;
				if(t==x+1) yR[x+1]=max(mid,yR[x+1]);
				else xR[x+1]=min(mid,xR[x+1]);
			}
			else l=mid+1;
		}
		//cout<<res<<'\n';
	}else{
		//cout<<x<<' '<<2<<'\n';
		int l=max(1,xL[x]),r=min(L-1,yL[x]-1);
		while(l<=r){
			int mid=(l+r+1)>>1;
			t=Query(mid,R);
			if(t>x){
				res=mid,l=mid+1;
				if(t==x+1) yL[x+1]=min(mid,yL[x+1]);
				else xL[x+1]=max(mid,xL[x+1]); 
			}
			else r=mid-1;
		}
		//cout<<res<<'\n';
	}
	if(x==0) L=R=res;
	ans[res]=x;
	int nL=std::min(L,res);
	int nR=std::max(R,res);
	for(int i=nL;i<L;i++){
		if(ans[i]==-1) emp.push(i);
	}
	L=nL;
	for(int i=R+1;i<=nR;i++){
		if(ans[i]==-1) emp.push(i);
	}
	R=nR;
	k=Query(L,R);
	return res;
}

void init(int c,int t){
	C=c,T=t;
	return;
}

std::vector<int> perm(int n){
	memset(ans,-1,sizeof(ans));
	while(!emp.empty()) emp.pop();
	k=0;
	nn=n;
	if(C==9 || C==10){
		ans[1]=0;
		int lst=1;
		for(int i=2;i<=n;i++){
			int t=Query(1,i);
			if(t==lst) emp.push(i);
			else{
				ans[i]=lst;
				for(int j=lst+1;j<t;j++){
					int s=emp.front();
					emp.pop();
					ans[s]=j;
				}
			}
			lst=t;
		}
	}else if(C==11 || C==12){
		L=1,R=1;
		k=Query(L,R);
		int p=Find(0);
		if(!p) ans[L]=0;
		int now=1,t;
		while(L>1 && R<n){
			if(L==2){
				t=Query(L-1,R);
				if(t>now){
					L--;
					ans[L]=now;
					now++;
				}else{
					R++;
					ans[R]=now;
					now++;
				}
			}
			else{
				t=Query(L-2,R);
				if(t==now){
					R++;
					ans[R]=now;
					now++;
				}else if(t==now+1){
					L--;
					ans[L]=now;
					now++;
					R++;
					ans[R]=now;
					now++;
				}else{
					L--;
					ans[L]=now;
					now++;
					L--;
					ans[L]=now;
					now++;
				}
			}
		}
		while(L>1){
			L--;
			ans[L]=now;
			now++;
		}
		while(R<n){
			R++;
			ans[R]=now;
			now++;
		}
	}else if(C<=14){
		L=1,R=1;
		k=Query(L,R);
		for(int i=0;i<n;i++){
			int p=Find(i);
			if(!p){
				if(i==0) ans[L]=0;
				else{
					int s=emp.front();
					emp.pop();
					ans[s]=i;
				}
			}
		}	
	}else{
		memset(xL,0,sizeof(xL));
		memset(xR,30,sizeof(xR));
		memset(yL,30,sizeof(yL));
		memset(yR,0,sizeof(yR));
		L=1,R=1;
		k=Query(L,R);
		for(int i=0;i<n;i++){
			int p=Find0(i);
			if(!p){
				if(i==0) ans[L]=0;
				else{
					int s=emp.front();
					emp.pop();
					ans[s]=i;
				}
			}
		}
	}
	RES.clear();
	for(int i=1;i<=n;i++) RES.push_back(ans[i]);
	return RES;
}
//自石山中解脱！ 



/*
hyw T1T2

现学现用这一块

监考员：因为省选也可能考察一些新颖的题目，所以有关编译的问题不可以问。运用你们毕生所学去解决它。

已完成今日毕生所学大学习 

神秘拼好分之 
15+[10,15]+10+[8,10]+[0,10]+[0,30]=??

给70行不行

两天总得有200分吧 
*/

/*
T2为何要为了交互而交互

还有apio环节 
*/

/*
signed main(){
	int c,t,n;
	std::cin>>c>>t>>n;
	init(c,t);
	perm(n);
	for(int i=1;i<=n;i++){
		std::cout<<ans[i]<<' ';
	}
	return 0;
}*/
/*
0 1
6
4 2 3 5 0 1

*/
