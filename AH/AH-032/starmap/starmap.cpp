#include "starmap.h"
#include<bits/stdc++.h>
#define debug(x) cerr<<"["<<#x<<"]: "<<x<<"\n";
#define ll long long
#define ull unsigned long long
#define ALL(x) x.begin(),x.end()
using namespace std;
const int INF=1e9;
const int MOD1=1e9+7,MOD2=998244353;
const int MOD=MOD1;
const int N=100005;
int cid;
void init(int c, int t) {
	cid=c;
    return;
}
namespace sub1{
	int a[20][20];
	int n,k;
	int mxm;
	struct node{
		int c[160];
		int len;
		node operator ^= (node y){
			node res;
			res.len=len;
			for(int i=0;i<len;i++){
				c[i]^=y.c[i];
				res.c[i]=c[i];
			}
			return res;
		}
	};
	
	vector<int> calc(vector<int> vec){
		vector<int> res;
		sort(ALL(vec));
		for(auto i:vec){
			if(!res.empty()&&res.back()==i){
				res.pop_back();
			}else{
				res.push_back(i);
			}
		}
		return res;
	}
	struct LB{
		node c[160];
		bool vis[160];
		vector<int> id[160];
		void clear(){
			for(int i=mxm;i>=0;i--){
				vis[i]=0;
				for(int j=0;j<=mxm;j++){
					c[i].c[j]=0;
				}
				id[i].clear();
			}
		}
		void insert(node x,int id_){
			vector<int> tmp;
			tmp.push_back(id_);
			for(int i=mxm-1;i>=0;i--){
				if(x.c[i]){
					if(!vis[i]){
						c[i]=x;
						id[i]=tmp;
						vis[i]=1;
						return;
					}else{
						x^=c[i];
						for(auto j:id[i]){
							tmp.push_back(j);
						}
						tmp=calc(tmp);
					}
				}
			}
		}
		void calc2(){
			for(int i=mxm;i>=0;i--){
				if(!vis[i])continue;
				for(int j=i-1;j>=0;j--){
					if(c[i].c[j]==1&&vis[j]){
						c[i]^=c[j];
						for(auto k:id[j]){
							id[i].push_back(k);
						}
						id[i]=calc(id[i]);
					}
				}
			}
		}
	}T;
	int ide[20][20];
	int ans[160];
	int orie[160];
	void solve1(){
		mxm=n*(n-1)/2;
		T.clear();
		int tot=0;
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				ide[i][j]=tot++;
			}
		}
		for(int i=0;i<=mxm;i++){
			orie[i]=0;
		}
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				if(a[i][j]){
					orie[ide[i][j]]=1;
				}
			}
		}
		for(int i=0;i<(1<<n);i++){
			if(__builtin_popcount(i)==k){
				node tmp;
				tmp.len=mxm;
				for(int x=1;x<=n;x++){
					for(int y=x+1;y<=n;y++){
						if(((i>>(x-1))&1)&&((i>>(y-1))&1)){
							tmp.c[ide[x][y]]=1;
						}else{
							tmp.c[ide[x][y]]=0;
						}
					}
				}
				T.insert(tmp,i);
			}
		}
		T.calc2();
		vector<int> ans;
		for(int i=mxm-1;i>=0;i--){
			if(T.vis[i]){
				debug(i);
				for(int j=0;j<mxm;j++){
					cerr<<T.c[i].c[j];
				}
				cerr<<"\n";
				if(!orie[i]){
					for(int j=0;j<mxm;j++){
						orie[j]^=T.c[i].c[j];
					}
					for(auto j:T.id[i]){
						ans.push_back(j);
					}
					ans=calc(ans);
					for(int j=0;j<mxm;j++){
						cerr<<orie[j];
					}
					cerr<<"\n";
				}
			}
		}
		int sum=0;
		for(int i=0;i<mxm;i++){
			sum+=orie[i];
		}
		debug(sum);
		report(sum);
		debug(sum);
		for(auto i:ans){
			vector<int> tmp;
			for(int j=1;j<=n;j++){
				if((i>>(j-1))&1){
					tmp.push_back(j);
				}
			}
			debug(i);
			invert(tmp);
		}
	}
}
namespace sub2{
	void solve2(){
		
	}
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    if(cid<=4){
		sub1::n=n;
		sub1::k=k;
		for(int i=1;i<=n;i++){
			for(int j=1;j<=n;j++){
				sub1::a[i][j]=0;
			}
		}
		for(int i=0;i<m;i++){
			sub1::a[min(u[i],v[i])][max(u[i],v[i])]=1;
		}
		sub1::solve1();
	}else if(cid<=7){
		
	}
}
