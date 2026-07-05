#include"perm.h"
#include<iostream>
#include<algorithm>
#include<unordered_map>
using namespace std;
using ll=long long;
const int N=5e4+5; 
int ID,T,n,mx;
void init(int c,int t){ID=c,T=t;}
unordered_map<ll,int>mp;
//inline int query(int l,int r){
//	cout<<l<<' '<<r<<endl;
//	int x;cin>>x;return x;
//}
inline int Qry(int l,int r){
	if(l==1&&r==n)return n;
//	if(l>r||l<1||r>n){
//		cerr<<"Wrong"<<endl;
//		return -1;	
//	}
	ll h=(ll)l*N+r;
	if(mp.count(h))return mp[h];
	int q=query(l-1,r-1);mp[h]=q,mx=max(mx,q);
	return q;
}
int p[N];vector<int>a;
int sta[N],topa,stp[N],topp;
inline void relax(){
	while(topa&&topp){
		int A=sta[topa--],P=stp[topp--];
		a[P-1]=A,p[A]=P;
	}
}
vector<int>perm(int NN){
	mp.clear();a.clear();topa=0,topp=0;
	n=NN;p[0]=n;a.resize(n);mx=0;
	for(int i=0;i<n;i++)a[i]=0;
	for(int i=1;i<=n;i++)p[i]=-1;
	if(ID==9||ID==10)p[0]=1,mp[1*N+1]=1;
	else {
		int l=1,r=n-1,res=n;
		while(l<=r){
			int mid=(l+r)>>1;
			if(Qry(1,mid)>0)res=mid,r=mid-1;
			else l=mid+1;
		}
		p[0]=res;
	}	
	int l=p[0],r=p[0];
	for(int i=1;i<n;i++){
		if(p[i]!=-1)continue;
		if(Qry(1,r)>i){ 
			int L=1,R=l-1,res=1;
			while(L<=R){
				int mid=(L+R)>>1;
				if(Qry(mid,r)>i)res=mid,L=mid+1;
				else R=mid-1;
			}
			for(int j=l-1;j>res;j--)stp[++topp]=j;
			l=res;
			p[i]=l,a[l-1]=i;int t=Qry(l,r);
			for(int j=i+1;j<t;j++)sta[++topa]=j;
			relax();
		}
		else{
			int L=r+1,R=n,res=n;
			while(L<=R){
				int mid=(L+R)>>1;
				if(Qry(l,mid)>i)res=mid,R=mid-1;
				else L=mid+1;
			}
			for(int j=r+1;j<res;j++)stp[++topp]=j;
			r=res;
			p[i]=r,a[r-1]=i;int t=Qry(l,r);
			for(int j=i+1;j<t;j++)sta[++topa]=j;
			relax();	
		}
	}
//	for(int i=0;i<n;i++)cout<<a[i]<<' ';
//	cout<<endl;
    return a;
}
//int main(){
//	perm(6);
//	return 0;
//}
