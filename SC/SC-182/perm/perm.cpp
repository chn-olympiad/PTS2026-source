#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef long long ll;
inline int read(){
	int ans=0,j=1;
	char c=getchar();
	while(c>'9' or c<'0'){
		if(c=='-')j=-1;
		c=getchar();
	}
	while(c>='0' and c<='9'){
		ans=(ans<<1)+(ans<<3)+c-'0';
		c=getchar();
	}
	return ans*j;
}
inline void write(ll x){
	if(x<0)putchar('-'),x=-x;
	if(x>9)write(x/10);
	putchar('0'+x%10); 
}
const int N=3e4+5;
unordered_map<int,bool>bk[N];
unordered_map<int,int>mp[N];
inline int lby(int l,int r){
	if(!bk[l][r])
		bk[l][r]=1,mp[l][r]=query(l,r);
	return mp[l][r]; 
}
void init(int c,int t){
	
}
inline int pre(int l,int r){//寻找数字0 
	if(l==r)return l;
	int mid=l+r>>1;
	if(lby(l,mid)>=1)return pre(l,mid);
	return pre(mid+1,r);
}
inline int get(int v,int l,int r,int g,bool vir){
	if(l>r)return -1;
	if(l==r){
		if(!vir){
			if(lby(l,g)>=v+1)return l;
			return -1;
		}else{
			if(lby(g,l)>=v+1)return l;
			return -1;
		}
	}
	int mid=l+r>>1;
	if(!vir){//在左侧寻找 
		if(lby(mid+1,g)>=v+1)return get(v,mid+1,r,g,vir);
		return get(v,l,mid,g,vir);
	}else{
		if(lby(g,mid)>=v+1)return get(v,l,mid,g,vir);
		return get(v,mid+1,r,g,vir);
	}
} 
std::vector<int> perm(int n){
	vector<int>a;
	for(int i=0;i<n;++i)
		a.push_back(-1),
		bk[i].clear(),mp[i].clear();
	
	int l=pre(0,n-1);
	int r=l;a[l]=0;
	for(int i=1;i<n;++i){//寻找数字i 
		if(lby(l,r)>i){
			for(int j=l;j<=r;++j)
				if(a[j]==-1){
					a[j]=i;
					break;
				}
			continue;
		}
		int g=get(i,0,l-1,r,0);
		if(g>=0){
			l=min(l,g),r=max(r,g);
			a[g]=i;
			continue;
		}
		g=get(i,r+1,n-1,l,1);
		if(g>=0){
			l=min(l,g),r=max(r,g);
			a[g]=i;
			continue;
		}
		
	}
	return a;
}