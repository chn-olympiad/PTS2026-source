#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll _=16384,M=998244353;
ll qp(ll x,ll y=M-2){ll z=1;for(;y;y>>=1,x=x*x%M)if(y&1)z=z*x%M;return z;}
ll n,m,A[_],B[_],R[_],w[_],i,j;
void NTT(ll n,ll a[]){
	ll t,i,j,g,h;
	for(i=0;i<n;i++)if(R[i]>i)swap(a[R[i]],a[i]);
	for(i=1,j=n>>1;i<n;i<<=1,j>>=1)for(g=0;g<n;g+=j<<1)for(h=0;h<j;h++){
		t=w[i*h]*a[g+h]%M;a[g+h]=(a[j+g+h]+M-t)%M;(a[j+g+h]+=t)%=M;
		// t=w[i*h]*a[j+g+h]%M;a[j+g+h]=(a[g+h]+M-t)%M;(a[g+h]+=t)%=M;
		// 你确定没超纲吗？NTT 怎么写啊？！！
	}
}
int main(){
	freopen("ntt.in","r",stdin);
	freopen("ntt.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>n>>m;ll N,t,i;
	for(i=0;i<n;i++)cin>>A[i];
	for(i=0;i<m;i++)cin>>B[i];
	N=8;
	R[0]=0;w[0]=1;
	for(i=1;i<N;i++){
		R[i]=(R[i>>1]>>1)|((i&1)?N>>1:0);
		w[i]=qp(3,(M-1)/N*i);
	}
/*
	NTT(N,A);
	for(i=0;i<N;i++)w[i]=qp(w[i]);
	NTT(N,A);
	for(i=0;i<N;i++)cout<<A[i]<<" \n"[i==N-1];
	return 0;
*/
// for(i=0;i<N;i++)cout<<R[i]<<" \n"[i==N-1];
// for(i=0;i<N;i++)cout<<w[i]<<" \n"[i==N-1];
	NTT(N,A);NTT(N,B);
for(i=0;i<N;i++)cout<<A[i]<<" \n"[i==N-1];
	for(i=0;i<N;i++)(A[i]+=B[i])%=M,w[i]=qp(w[i]);
	NTT(N,A);t=qp(N);
	for(i=0;i<N;i++)(A[i]*=t)%=M;
	// for(i=0;i<n+m-1;i++)cout<<A[i]<<" \n"[i==n+m-2];
	for(i=0;i<n+m-1;i++)if(!A[i])cerr<<"ERR1\n";
	for(i=n+m-1;i<N;i++)if(A[i])cerr<<"ERR2\n";
	for(i=0;i<N;i++)cout<<A[i]<<" \n"[i==N-1];
}