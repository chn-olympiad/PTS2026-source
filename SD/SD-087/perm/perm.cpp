#include<bits/stdc++.h>
#include "perm.h"
#define ll long long
using namespace std;

namespace subtaskC{
	const int N=3e4+5;
	int fa[N];
	vector<int>ans;
	
	int find(int x){
		if(fa[x]==x) return x;
		else return fa[x]=find(fa[x]);
	}
	
	void merge(int x,int y){
		int fx=find(x),fy=find(y);
		if(fx==fy) return ;
		fa[fx]=fy;
	}
	
	void del(int x){merge(x,x+1);}

	vector<int> solve(int n){
		int l=0,r=n-1,mid,res=r,val;
		while(l<=r){
			mid=l+r>>1;
			val=query(0,mid);
			if(val!=0) res=mid,r=mid-1;
			else l=mid+1;
		}
		for(int i=0;i<n;i++) fa[i]=i;
		ans.clear();
		ans.resize(n);
		ans[res]=0;del(res);
		val=1;
		int L=res,R=res;
		int now=1;
		while(now<n){
			if(now<val){
				while(now<val){
					int x=find(L);
					del(x);
					ans[x]=now;
					now++;
				}
				continue;
			}
			if(0<=L-1&&(R+1>n-1||query(0,R)>now)){
				l=0,r=L-1;res=0;
				while(l<=r){
					mid=l+r>>1;
					val=query(mid,R);
					if(val>now) res=mid,l=mid+1;
					else r=mid-1;
				}
				ans[res]=now;del(res);L=res;now++;
			}
			else{
				l=R+1,r=n-1,res=r;
				while(l<=r){
					mid=l+r>>1;
					val=query(L,mid);
					if(val>now) res=mid,r=mid-1;
					else l=mid+1;
				}
				ans[res]=now;del(res);R=res;now++;
			}
			val=query(L,R);
		}
		return ans;
	}
}

int ppid;

void init(int ID,int T){
	ppid=ID;
	return ;
}

namespace subtaskA{
	const int N=3e4+5;
	int fa[N];
	
	int find(int x){
		if(fa[x]==x) return x;
		else return fa[x]=find(fa[x]);
	}
	
	void merge(int x,int y){
		int fx=find(x),fy=find(y);
		if(fx==fy) return;
		fa[fx]=fy;
	}
	
	void del(int x){merge(x,x+1);}
	
	vector<int> solve(int n){
		for(int i=0;i<n;i++) fa[i]=i;
		vector<int>ans(n);
		ans[0]=0;del(0);
		int now=1;
		for(int i=1;i<n;i++){
			int val=query(0,i);
			if(val>now){
				ans[i]=now;
				now++;del(i);
			}
			while(val>now){
				int x=find(0);
				ans[x]=now;
				now++;del(x);
			}
		}
		return ans;
	}
}

namespace subtaskB{
	vector<int> solve(int n){
		vector<int>ans(n);
		int l=0,r=n-1,mid,res=r;
		while(l<=r){
			mid=l+r>>1;
			if(query(0,mid)>0) res=mid,r=mid-1;
			else l=mid+1;
		}
		ans[res]=0;
		l=res-1,r=res+1;
		int now=1;
		while(l>=0&&r<n){
			int val=query(l,r-1);
			if(val==now){
				ans[r]=now;
				r++;now++;	
			}
			else{
				ans[l]=now;
				l--;now++;
			}
		}
		while(l>=0){
			ans[l]=now;
			l--;now++;
		}
		while(r<n){
			ans[r]=now;
			r++;now++;
		}
		return ans;
	}
}

namespace subtaskot{
	const int N=3e4+5;
	int fa[N];
	vector<int>ans;
	
	int find(int x){
		if(fa[x]==x) return x;
		else return fa[x]=find(fa[x]);
	}
	
	void merge(int x,int y){
		int fx=find(x),fy=find(y);
		if(fx==fy) return ;
		fa[fx]=fy;
	}
	
	void del(int x){merge(x,x+1);}

	vector<int> solve(int n){
		int l=0,r=n-1,mid,res=r,val;
		while(l<=r){
			mid=l+r>>1;
			val=query(0,mid);
			if(val!=0) res=mid,r=mid-1;
			else l=mid+1;
		}
		for(int i=0;i<n;i++) fa[i]=i;
		ans.clear();
		ans.resize(n);
		ans[res]=0;del(res);
		val=1;
		int L=res,R=res;
		int now=1,LS=0,RS=0;
		while(now<n){
			if(now<val){
				while(now<val){
					int x=find(L);
					del(x);
					ans[x]=now;
					now++;
				}
				continue;
			}
			if(0<=L-1&&now<LS){
				while(0<=L-1){
					val=query(L-1,R);L--;
					if(val>now){
						ans[L]=now;
						now++;del(L);
						break;
					}
				}
				continue;
			}
			if(R+1>n-1){
				while(0<=L-1){
					val=query(L-1,R);L--;
					if(val>now){
						ans[L]=now;
						now++;del(L);
						break;
					}
				}
				continue;
			}
			if(0>L-1){
				while(R+1<=n-1){
					val=query(L,R+1);R++;
					if(val>now){
						ans[R]=now;
						now++;del(R);
						break;
					}
				}
				continue;
			}
			LS=query(0,R);
			if(LS>now){
				while(0<=L-1){
					val=query(L-1,R);L--;
					if(val>now){
						ans[L]=now;
						now++;del(L);
						break;
					}
				}
			}
			else{
				while(R+1<=n-1){
					val=query(L,R+1);R++;
					if(val>now){
						ans[R]=now;
						now++;del(R);
						break;
					}
				}
			}
		}
		return ans;
	}
}

vector<int> perm(int n){
	if(ppid>=9&&ppid<=10) return subtaskA::solve(n);
	else if(ppid>=11&&ppid<=12) return subtaskB::solve(n);
	else if(ppid>=13&&ppid<=14) return subtaskC::solve(n);
	else return subtaskot::solve(n);
}
