#include<bits/stdc++.h>
#include "perm.h"
#define umap unordered_map
#define mset multiset
#define pb push_back
#define mkp make_pair
#define yes cout<<"Yes\n"
#define no cout<<"No\n"
#define fi first
#define se second
#define all(x) (x).begin(),(x).end()
#define tmax(x,y) (x)=max(x,y)
#define tmin(x,y) (x)=min(x,y)
#define cout(x) cout<<fixed<<setprecision(x)

using namespace std;
typedef long long LL;typedef pair<int,int> PII;
typedef vector<int> vi;typedef vector<PII> vp;
typedef array<int,3> a3;typedef vector<a3> va3;

const int N=3e4+5;
int ty;

void init(int c,int t){
	ty=c;
}
vi perm(int n){
	vi ans(n,-1);
	int l=0,r=0;
	{
		if(9<=ty&&ty<=10){
			l=r=0;
			ans[r]=0;
		}else{
			int L=0,R=n-1,mid,res=-1;
			while(L<=R){
				mid=L+R>>1;
				int x=query(0,mid);
				if(x>0){
					res=mid;
					R=mid-1;
				}else{
					L=mid+1;
				}
			}
			l=r=res;
			ans[r]=0;
		}
	}
	for(int v=1;v<n;){
		int tmp=r;
		{
			int L=r+1,R=n-1,mid,res=-1,val=-1;
			while(L<=R){
				mid=L+R>>1;
				int x=query(l,mid);
				if(x>v){
					res=mid,val=x;
					R=mid-1;
				}else{
					L=mid+1;
				}
			}
			if(~res){
				r=res;
				ans[r]=v;
				for(int i=v+1,j=r-1;i<val;j--){
					if(~ans[j]) continue;
					ans[j]=i;
					i++;
				}
				v=val;
				continue;
			}
		}
		r=tmp;
		{
			int L=0,R=l-1,mid,res=-1,val=-1;
			while(L<=R){
				mid=L+R>>1;
				int x=query(mid,r);
				if(x>v){
					res=mid,val=x;
					L=mid+1;
				}else{
					R=mid-1;
				}
			}
			if(~res){
				l=res;
				ans[l]=v;
				for(int i=v+1,j=l+1;i<val;j++){
					if(~ans[j]) continue;
					ans[j]=i;
					i++;
				}
				v=val;
			}
		}
	}
	return ans;
}
/*
0 1
6
4 2 3 5 0 1

*/
