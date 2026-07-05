#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

int opt_c;
const int N=3e4+5;


void init(int c,int t){
	opt_c=c;
	return ;
}

int a[N],pre[N],bac[N];
#define pii pair<int,int>
map<pii,int> mp;

int b[N],cnt=0;

//int query(int l,int r){
//	vector<int> vec;
//	for(int i=l;i<=r;++i) vec.push_back(b[i]);
//	sort(vec.begin(),vec.end());
//	if(vec[0]!=0) return 0;
//	for(int i=1;i<r-l+1;++i) if(vec[i-1]+1!=vec[i]) return vec[i-1]+1;
//	return r-l+1;
//}
//
//int check(int l,int r){
//	vector<int> vec;
//	for(int i=l;i<=r;++i) vec.push_back(a[i]);
//	sort(vec.begin(),vec.end());
//	if(vec[0]!=0) return 0;
//	for(int i=1;i<r-l+1;++i) if(vec[i-1]+1!=vec[i]) return vec[i-1]+1;
//	return r-l+1;
//}

int get(int l,int r){
	--l,--r;
	int res=mp[{l,r}];
	if(res) return res-1;
	++cnt;
	res=query(l,r);
	mp[{l,r}]=res+1;
	return res;
}

int las[N],ne[N];
int del(int x){
	las[ne[x]]=las[x];
	ne[las[x]]=ne[x];
}

std::vector<int> solve(int n,int goal){
	int l=goal,r=goal;
	for(int s=1;s<n;++s){
		if(l==1) a[++r]=s;
		else if(r==n) a[--l]=s;
		else{
			int tmp=get(l-1,r);
			if(tmp!=s) a[--l]=s;
			else a[++r]=s;
		}
	} 
	vector<int> ans;
	for(int i=1;i<=n;++i) ans.push_back(a[i]);
	return ans;
}

std::vector<int> perm(int n){
	int L,R;
	if(n==1) return vector<int>{0};
	for(int i=1;i<=n;++i) a[i]=0;
	for(int i=1;i<=n;++i) las[i]=i-1,ne[i]=i+1;
	ne[0]=1;
	mp.clear();
	
	int l=1,r=n;
	while(l<=r){
		int mid=(l+r)>>1;
		int tmp=get(l,mid);
		if(tmp!=0) r=mid-1;
		else l=mid+1;
	}
	a[l]=0;
	L=R=l;
	int pos=l; del(l);
	if(11<=opt_c && opt_c<=12) return solve(n,l);
	for(int i=0;i<=n;++i) pre[i]=bac[i]=-1;
	for(int s=1;s<n;++s){
		int res=get(L,R);
		if(res!=s){
			int goal=ne[L-1];
			a[goal]=s; del(goal);
//			for(int i=L+1;i<R;++i) if(!a[i] && i!=pos){
//				a[i]=s; break;
//			}
			continue;
		}
		
		res=get(1,R);
		if(res!=s){
			l=1,r=L-1;
			while(l<=r){
				int mid=(l+r)>>1;
				int tmp=get(mid,R);
				if(tmp!=s) l=mid+1;
				else r=mid-1;
			}
			a[r]=s;
			L=r; del(r);
		}
		else{
			l=R+1,r=n;
			while(l<=r){
				int mid=(l+r)>>1;
				int tmp=get(L,mid);
				if(tmp!=s) r=mid-1;
				else l=mid+1;
			}
			a[l]=s;
			R=l; del(l);
		}
	}
	vector<int> ans;
	for(int i=1;i<=n;++i) ans.push_back(a[i]);
	return ans;
}


//int main(){
//	freopen("perm3.in","r",stdin);
//	
//	int c,T; scanf("%d%d",&c,&T);
//	opt_c=c;
//	printf("%d\n",opt_c);
//	while(T--){
//		cnt=0;
//		int len; scanf("%d",&len);
//		for(int i=0;i<len;++i) scanf("%d",&b[i]);
//		vector<int> v=perm(len);
//		for(int i=1;i<=len;++i) a[i]=v[i-1];
//		for(int i=1;i<=len;++i) printf("%d ",a[i]);
//		printf("\n");
//		printf("%d\n",cnt);
//		int opt=1;
//		for(int i=1;i<=len&&opt;++i){
//			for(int j=i;j<=len;++j){
//				if(check(i,j)!=query(i-1,j-1)){
//					printf("WA\n");
//					opt=0; break;
//				}
//			}
//		}
//		if(opt) printf("AC:%d\n",cnt);
//	}
//} 
