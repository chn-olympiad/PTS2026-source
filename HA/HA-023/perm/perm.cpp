#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
#define For(i,a,b) for(int i=a;i<=b;i++)
#define Rep(i,a,b) for(int i=a;i>=b;i--)
#define mk make_pair
#define pb push_back
typedef vector<int>Vnt;
const int N=3e4+10;
void init(int c,int t){
	
}
Vnt perm(int n){
	Vnt	Ans(n),V(n);
	For(i,0,n-1)Ans[i]=-1,V[i]=0; 
	int l=0,r=n-1,id=n-1;
	while(l<=r){
		int mid=(l+r)>>1;
		if(query(l,mid)!=0){
			r=mid-1;id=mid;
		}
		else{
			l=mid+1;
		}
	}
	Vnt A(n);Ans[id]=0;V[0]=1;
	int L=id,R=id,B=sqrt(n);
	For(i,1,n-1)if(!V[i]){
		if(L==0&&R==n-1)break;
		if(query(L,n-1)!=i){
			if(R==n-1)continue;
			int P=R+1,f=query(L,P);
			if(f<=i)while(P+B<=n-1&&query(L,P+B)<=i)P+=B;
			For(j,P,n-1){
				int W=f;
				if(!f)W=query(L,j);f=0;
				if(W>i){
					Ans[j]=i;V[i]=1;
					int p=j-1;
					For(e,i+1,W-1){
						while(Ans[p]!=-1)p--;
						Ans[p]=e;V[e]=1;
					}R=j;break;
				}
			}
		}
		else{
			if(L==0)continue;
			int P=L-1,f=query(P,R);
			if(f<=i)while(P>=B&&query(P-B,R)<=i)P-=B;
			Rep(j,P,0){
				int W=f;
				if(!f)W=query(j,R);
				f=0;
				if(W>i){
					Ans[j]=i;V[i]=1;
					int p=j+1;
					For(e,i+1,W-1){
						while(Ans[p]!=-1)p++;
						Ans[p]=e;V[e]=1;
					}L=j;break;
				}
			}
		}
	}
	int cnt=n-1;
	For(i,1,n){
		if(Ans[i]==-1){
			while(V[cnt])cnt--;
			Ans[i]=cnt;cnt--;
		}
	}
	return Ans;
} 
