#include<bits/stdc++.h>
#include"perm.h"
namespace PERM{
	using namespace std;
	#define ve vector<int>
	const int N=5e4+2;
	int n,p,a[N],b[N];
	set<int>st;
	ve c;
	void slv(){
		p=n-1;
		for(int i=0;i<n-1;i++){
			a[i]=query(i+1,n-1);
			if(!a[i]){p=i;break;}
		}
		for(int i=n-1;i>p;i--)a[i]=query(0,i-1);
		fill(b,b+n,-1),a[p]=0,b[0]=p;
		for(int i=0;i<p;i++)
			if(b[a[i]]<0)b[a[i]]=i;
		for(int i=n-1;i>p;i--)
			if(b[a[i]]<0)b[a[i]]=i;
		c=ve(n);
		int l=-1,r=n,L=n,R=n;
		for(int i=n-1,x;~i;i--){
			if(~(x=b[i])){
				c[x]=i;
				if(x<=p){
					while((++l)<x){
						auto it=st.lower_bound(L);
						c[l]=*it,st.erase(it);
					}
					L=i;
				}
				if(x>=p){
					while((--r)>x){
						auto it=st.lower_bound(R);
						c[r]=*it,st.erase(it);
					}
					R=i;
				}
			}
			else st.insert(i);
		}
	}
	#undef ve
}
void init(int c,int t){}
std::vector<int>perm(int n){
	PERM::n=n;
	PERM::slv();
	return PERM::c;
}