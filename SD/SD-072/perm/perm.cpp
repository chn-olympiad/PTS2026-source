#include "perm.h"
#include<bits/stdc++.h>
//using namespace std;
#define ll long long
const ll N=2e5+10;
ll cc;
ll a[N];
bool fl[N];
void init(int c,int t){
	cc=c;
	return ;
}

bool num_fl[15]={0};
ll qu[15][15]={0};
std::vector<int> v;
std::vector<int> dfs(ll x,ll st,ll n){
	if(st>0) v.push_back(x);
	if(st==n){
//		for(auto i:v){
//			std::cout<<i<<' ';
//		}
//		std::cout<<'\n';
		for(int i=0;i<n;i++){
			ll minnum=0;bool tmpfl[20]={0};
			for(int j=i;j<n;j++){
				tmpfl[v[j]]=1;
				while(tmpfl[minnum]==1){
					minnum++;
				}
				if(minnum!=qu[i][j]){
					v.pop_back();
					num_fl[x]=0;
					return {};
				}
			}
		}
		num_fl[x]=0;
		return v;
	}
	ll res=0;
	for(int i=0;i<n;i++){
		if(!num_fl[i]){
			num_fl[i]=1;
			std::vector<int> tmp=dfs(i,st+1,n);
			num_fl[i]=0;
			if(tmp.size()){
				return tmp;
			}
		}
	}
	v.pop_back();
	return {};
}
std::vector<int> perm(int n){
	std::vector<int> res(n);
	for(int i=0;i<n;i++){
		fl[i]=0; 
	}
	if(cc==9||cc==10){
		res[0]=0;
		ll now_max=1;
		for(int i=1;i<n;i++){
			a[i]=query(0,i);
			fl[a[i]]=1;
		}
		a[0]=1;
		fl[a[0]]=1;
		for(int i=1;i<n;i++){
			if(a[i]!=a[i-1]){
				res[i]=a[i-1];
			}
			else{
				while(fl[now_max]){
					now_max++;
				}
				res[i]=now_max;
				now_max++;
			}
		}
	}
	else if(cc==11||cc==12){
		ll l=0,r=n-1;
		while(l<=r){
			ll mid=(l+r)>>1;
			if(query(0,mid)!=0){
				r=mid-1;
			}
			else{
				l=mid+1;
			}
		}
//		std::cout<<r+1<<'\n';
		ll k=r+1;
		if(k==0){
			for(int i=0;i<n;i++){
				res[i]=i;
			} 
			return res;
		}
		if(k==n){
			for(int i=n-1;i>=0;i--){
				res[i]=n-i-1;
			}
			return res;
		}
		else{
			ll i=k;
			ll j=k+1;
			ll now_should=2;
			while(j<=n-1){
				ll now=query(i,j);
//				std::cout<<i<<' '<<j<<'\n';
				while(now!=now_should&&i>0){
					i--;
					res[i]=now_should-1;
					now_should++;
					now=query(i,j);
				}
				res[j]=now_should-1;
				now_should++;
				j++;
			}
			while(i>0){
				i--;
				res[i]=now_should-1;
				now_should++;
			}
//			for(auto i:res){
//				std::cout<<i<<' ';
//			}
			return res;
		}
	}
	else if(cc==1||cc==2||cc==3){
		memset(num_fl,0,sizeof num_fl);
		v.clear();
		for(int i=0;i<n;i++){
			for(int j=i;j<n;j++){
				qu[i][j]=query(i,j);
			}
		}
		std::vector<int> ans=dfs(n,0,n);
//		for(auto i:ans){
//			std::cout<<i<<' ';
//		} 
		return ans;
	}
	return res;
}
/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
1 1
6
4 2 3 5 0 1

*/
