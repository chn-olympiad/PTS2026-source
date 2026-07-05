#include<bits/stdc++.h>
#include "perm.h"
#define LL long long
using namespace std;
const int N=30004;
int cs;
void init(int c, int t) {
	cs=c;
    return;
}
int a[N];
bool vis[N];
void print(int n,vector<int> s){
	for(int i=0;i<n;i++){
		cout<<s[i]<<' ';
	}
	cout<<endl;
}
vector<int> solveA(int n){
	vector<int>ans;
	for(int i=0;i<n;i++)ans.push_back(0);
	for(int i=1;i<n;i++){
		a[i]=query(0,i);
		//cout<<a[i]<<' ';
	}
	//cout<<endl;
	for(int i=1;i<n;i++)vis[i]=0;
	for(int i=1;i<n-1;i++){
		if(a[i]!=a[i+1]){
			ans[i+1]=a[i];
			vis[a[i]]=1;
		}
	}
	/*
	for(int i=0;i<n;i++){
		cout<<ans[i]<<' ';
	}
	cout<<endl;
	*/
	int j=1;
	for(int i=1;i<n;i++){
		if(ans[i])continue;
		while(vis[j]&&j<n)j++;
		ans[i]=j;
		j++;
	}
	//print(n,ans);
	return ans;
}
int b[15][15];
vector<int> solve0(int n){
	vector<int>ans;
	for(int i=0;i<n;i++)ans.push_back(0);
	for(int i=0;i<n;i++){
		a[i]=i;
	}
	for(int i=0;i<n;i++){
		for(int j=i;j<n;j++){
			b[i][j]=query(i,j);
		}
	}
	do{
		bool flg=1;
		for(int i=0;i<n;i++){
			for(int j=0;j<n;j++)vis[j]=0;
			int k=0;
			for(int j=i;j<n;j++){
				vis[a[j]]=1;
				while(k<n&&vis[k])k++;
				if(k!=b[i][j]){
					flg=0;
					break;
				}
			}
			if(!flg)break;
		}
		if(flg){
			for(int i=0;i<n;i++)ans[i]=a[i];
			break;
		}
	}while(next_permutation(a,a+n));
	//print(n,ans);
	return ans;
}
int find(int x,int l,int r){
	//cout<<l<<' '<<r<<endl;
	if(l==r){
		return l;
	}
	int mid=(l+r)>>1;
	//cout<<l<<' '<<mid<<endl;
	int mx=query(l,mid);
	if(mx>x)return find(x,l,mid);
	return find(x,mid+1,r);
}
int findl(int x,int ll,int l,int r){
	if(l==r){
		return l;
	}
	int mid=(l+r)>>1;
	int mx=query(ll,mid);
	if(mx>x)return findl(x,ll,l,mid);
	return findl(x,ll,mid+1,r);
}
int findr(int x,int rr,int l,int r){
	if(l==r){
		return l;
	}
	int mid=(l+r)>>1;
	int mx=query(mid+1,rr);
	if(mx>x)return findr(x,rr,mid+1,r);
	return findr(x,rr,l,mid);
}
vector<int> solveB(int n){
	vector<int>ans;
	for(int i=0;i<n;i++)ans.push_back(0);
	int p=find(0,0,n-1);
	int j=p,i=p;
	int now=1;
	if(n-p<p+1){
		while(i+1<n&&j-1>=0){
			//right
			int mx=query(j,i+1);
			if(mx==now){
				ans[--j]=now;
			}else{
				ans[++i]=now;
			}
			now++;
		}
	}else{
		while(i+1<n&&j-1>=0){
			//left
			int mx=query(j-1,i);
			if(mx!=now){
				ans[--j]=now;
			}else{
				ans[++i]=now;
			}
			now++;
		}
	}
	while(i+1<n)ans[++i]=now,now++;
	while(j-1>=0)ans[--j]=now,now++;
	//print(n,ans);
	return ans;
}
int ls[N];
vector<int> solveC(int n){
	vector<int>ans;
	for(int i=0;i<n;i++)ans.push_back(0);
	for(int i=0;i<n;i++)vis[i]=0;
	int p,tp;
	p=find(0,0,n-1);
	tp=p;
	vis[0]=1;
	int l=p,r=p;
	for(int i=1;i<n;i++){
	//	cout<<"i: "<<i<<endl;
	//	cout<<"l r: "<<l<<' '<<r<<endl;
		int mx;
		p=0;
		bool flg=0;
		if(l!=r){
			mx=query(l,r);
			if(mx>i){
				flg=1;
				ls[i]=l;
			}
		}
		//cout<<"flg: "<<flg<<endl;
		//print(n,ans);
		if(flg)continue;
		if(query(0,r)<i+1){
			p=findl(i,l,r+1,n-1);
		}else {
			p=findr(i,r,0,l-1);
		}
		//cout<<"p: "<<p<<'\n';
		vis[i]=1;
		l=min(l,p);
		r=max(r,p);
		ans[p]=i;
	}
	set<int>s;
	for(int j=0;j<n;j++){
		if(!ans[j]&&j!=tp){
			s.insert(j);
		}
	}
	for(int i=0;i<n;i++){
		if(vis[i])continue;
		auto it=s.lower_bound(ls[i]);
		ans[*it]=i;
		s.erase(it);
		/*
		for(int j=ls[i];j<=rs[i];j++){
			if(!ans[j]&&j!=tp){
				ans[j]=i;
				break;
			}
		}*/
	}
	//print(n,ans);
	return ans;
}
vector<int> perm(int n) {
	//cout<<"Case: "<<cs<<endl;
	if(cs==9||cs==10){
		return solveA(n);
	}else if(cs>=1&&cs<=3){
		return solve0(n);
	}else if(cs==11||cs==12){
		return solveB(n);
	}else if(cs>=0){
		return solveC(n);
	}
	return vector<int>{4, 2, 5, 3, 0, 1};
}
/*

9 3 4 5 0 1 6 7 8 2 

*/