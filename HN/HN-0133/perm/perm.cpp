#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int maxn=3e4+5;
int C,T,l,r,a[maxn],cxz;
bool vis[maxn],visz[maxn];
string x;
void init(int c,int t){
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
	C=c;
	T=t;
}
/*
int query(int x,int y){
	int a;
	cout<<x<<" "<<y<<"::::\n";
	cin>>a;
	return a;
}
*/
struct aaa{
	int lt,rt,id;
}e[maxn];
int cnt;
int lft,rft;
void add(int x,bool op){
	e[++cnt].id=x;
	if(lft==-1){
		lft=rft=cnt;
		e[cnt].lt=e[cnt].rt=-1;
	}
	else{
		if(!op){
			e[cnt].lt=-1;
			e[cnt].rt=lft;
			e[lft].lt=cnt;
			lft=cnt;
		}
		else{
			e[cnt].rt=-1;
			e[cnt].lt=rft;
			e[rft].rt=cnt;
			rft=cnt;
		}
	}
}
void cx(int lt,int rt,bool op){
	int mid;
	lt--,rt++;
	if(op==0){
		while(lt+1<rt){
			mid=(lt+rt)>>1;
			if(query(mid-1,r-1)<=cxz){rt=mid;}
			else{lt=mid;}
		}
	//	cout<<cxz<<" "<<lt<<"::::::;;;;\n";
		for(int i=l-1;i>=lt;i--){add(i,0);}
		int f=query(lt-1,r-1),i=lft;
		while(cxz<f){
		//	cout<<cxz<<" "<<e[i].id<<" bd\n";
			vis[e[i].id]=visz[a[e[i].id]=cxz++]=1;
			i=e[i].rt;
			if(i==-1){lft=rft=-1;}
			else{e[i].lt=-1;}
			lft=i;
		}
		l=lt;
	}
	else{
		while(lt+1<rt){
			mid=(lt+rt)>>1;
			if(query(l-1,mid-1)>cxz){rt=mid;}
			else{lt=mid;}
		}
	//	cout<<cxz<<" "<<rt<<"::::::;;;;\n";
		for(int i=r+1;i<=rt;i++){add(i,1);}
		int f=query(l-1,rt-1),i=rft;
		while(cxz<f){
			vis[e[i].id]=visz[a[e[i].id]=cxz++]=1;
			i=e[i].lt;
			if(i==-1){lft=rft=-1;}
			else{e[i].rt=-1;}
			rft=i;
		}
		r=rt;
	}
}
std::vector<int>dan;
std::vector<int> perm(int n){
	cnt=0;
	dan.clear();
	lft=rft=-1;
	if(C==9||C==10){
		dan.clear();
		for(int i=1;i<=n;i++){
			vis[i]=0;
			visz[i-1]=0;
		}
		l=r=1;
		a[r]=0;
		visz[0]=vis[r]=1;
		cxz=1;
		while(cxz<n){
			if(r<n){cx(r+1,n,1);}
			else{break;}
		}
		int cxz=0;
		for(int i=1;i<=n;i++){
			if(vis[i]==0){
				while(cxz<n&&visz[cxz]==1){cxz++;}
				visz[a[i]=cxz++]=1;
			}
		}
		for(int i=1;i<=n;i++){
			dan.push_back(a[i]);
		}
		return dan;
	}
	if(C==11||C==12){
		for(int i=1;i<=n;i++){
			if(query(i-1,i-1)==1){
				a[i]=0;
				l=r=i;
				break;
			}
		}
		for(int i=1;i<n;i++){
			if(l>1&&query(l-2,r-1)==i+1){a[--l]=i;}
			else{a[++r]=i;}
		}
		for(int i=1;i<=n;i++){dan.push_back(a[i]);}
		return dan;
	}
	l=0,r=n+1;
	for(int i=1;i<=n;i++){
		vis[i]=0;
		visz[i-1]=0;
	}
	int mid;
	while(l+1<r){
		mid=(l+r)>>1;
		if(query(l,mid-1)==0){l=mid;}
		else{r=mid;}
	}
	l=r;
	a[r]=0;
	visz[0]=vis[r]=1;
	cxz=1;
	while(cxz<n){
//		cout<<cxz<<" "<<l<<" "<<r<<"_____\n";
		if(l>1&&query(0,r-1)>cxz){cx(1,l-1,0);}
		else if(r<n){cx(r+1,n,1);}
		else{break;}
	//	if(lft==-1){cout<<"????????? -1\n";}
	//	else{for(int i=lft;i!=-1;i=e[i].rt){cout<<e[i].id<<" ";}cout<<"??????????1\n";}
	}
	int cxz=0;
	for(int i=1;i<=n;i++){
		if(vis[i]==0){
			while(cxz<n&&visz[cxz]==1){cxz++;}
			visz[a[i]=cxz++]=1;
		}
	}
	for(int i=1;i<=n;i++){
		dan.push_back(a[i]);
	}
	return dan;
}
/*
int main(){
	init(0,2);
	while(T--){
	auto f=perm(8);
	for(auto i:f){
		cout<<i<<" ";
	}
	cout<<"\n";
}
	return 0;
}
*/
