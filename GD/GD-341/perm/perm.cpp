#include "perm.h"
std::vector<int>a;
void init(int c, int t) {
    return;
}
int ans[300005];
bool bz[300005]; 
int dfs(int l,int r){
	if(l==r){
		return l;
	}
	int mid=(l+r)/2;
	if(query(0,mid)!=0){
		return dfs(l,mid);
	}
	else{
		return dfs(mid+1,r);
	}
}
int tr[120005];
int min(int x,int y){
	if(x<=y)return x;
	return y;
}
void build(int x,int l,int r){
	if(l==r){
		tr[x]=l;
		return;
	}
	int mid=(l+r)/2;
	build(x*2,l,mid);
	build(x*2+1,mid+1,r);
	tr[x]=min(tr[x*2],tr[x*2+1]);
}
void gai(int x,int l,int r,int p,int v){
	if(l==r){
		tr[x]=v;
		return;
	}
	int mid=(l+r)/2;
	if(p<=mid){
		gai(x*2,l,mid,p,v);
	}
	else gai(x*2+1,mid+1,r,p,v);
	tr[x]=min(tr[x*2],tr[x*2+1]);
}
int query1(int x,int l,int r,int L,int R){
	if(l>=L&&r<=R)return tr[x];
	int ans1=1e9;
	int mid=(l+r)/2;
	if(L<=mid){
		ans1=min(ans1,query1(x*2,l,mid,L,R));
	}
	if(R>mid){
		ans1=min(ans1,query1(x*2+1,mid+1,r,L,R));
	}
	return ans1;
}
std::vector<int> perm(int n) {
	
	build(1,0,n-1);
    a.clear();
	for(int i=0;i<n;++i){
   		ans[i]=-1;
   		bz[i]=0;
	}
	bz[0]=1;
	int l=dfs(0,n-1),r=l;
	ans[l]=0;
	gai(1,0,n-1,l,1e9);
	int p=0;
	while(l!=0||r!=n-1){
		int now=query(l,n-1);
		if(r!=n-1&&now>p+1){
			int tmp;
			while((tmp=query(l,++r))==p+1);
			ans[r]=p+1;
			bz[p+1]=1;
			gai(1,0,n-1,r,1e9);
			for(int i=p+2;i<tmp;++i){
				int w=query1(1,0,n-1,l,r);
				gai(1,0,n-1,w,1e9);
				ans[w]=i;
				bz[i]=1;
			}
			p=tmp-1;
		}
		else{
			int tmp;
			while((tmp=query(--l,r))==p+1);
			ans[l]=p+1;
			bz[p+1]=1;
			gai(1,0,n-1,l,1e9);
			for(int i=p+2;i<tmp;++i){
				int w=query1(1,0,n-1,l,r);
				gai(1,0,n-1,w,1e9);
				ans[w]=i;
				bz[i]=1;
			}
			p=tmp-1;
		}
	}
	for(int i=0;i<n;++i)a.push_back(ans[i]);
    return a;
}
