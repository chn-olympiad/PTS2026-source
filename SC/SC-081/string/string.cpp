#include<bits/stdc++.h>
#define ll long long 
using namespace std;
inline int read(){
	int x=0,f=1; char c=0;
	while(!isdigit(c)){
		if(c=='-') f=-1;
		c=getchar();
	}
	while(isdigit(c)){
		x=(x<<3)+(x<<1)+(c-'0');
		c=getchar();
	}
	return x*f;
}
const int N=3010;
int n,k;
string s,t;
inline int calc(int m){
	int cnt=0;
	for(int i=1;i<=m;i++){
		int p=0,L=i,R=m;
		while(L<=R){
			int mid=(L+R)>>1;
			if(t.substr(i,mid-i+1)<s) p=max(p,mid-i+1),L=mid+1;
			else R=mid-1; 
		}
		cnt+=p;
	}
	return cnt;
}
inline void Solve(){
	n=read(),k=read();
	cin>>s;
	for(int m=n;m<=15;m++){
		t="*";
		for(int i=1;i<=m-n;i++) t+='0';
		t+=s;
//		cerr<<"t : "<<t<<"\n";
		if(calc(m)<k) continue;
		for(int S=0;S<=(1<<m)-1;S++){
			t="*";
			for(int i=1;i<=m;i++) t+=(char)(((S>>(m-i))&1)+'0');
//			cerr<<"t : "<<t<<"\n";
			bool flag=false;
			for(int i=1;i+n-1<=m;i++){
				if(t.substr(i,n)==s){
					flag=true;
					break;
				}
			}
//			cerr<<"flag : "<<flag<<"\n";
			if(!flag) continue;
//			cerr<<"cnt : "<<cnt<<"\n";
			if(calc(m)==k){
				cout<<t.substr(1,m)<<"\n";
				return;
			}
		}
	}
	puts("Impossible");
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c=read(),t=read();
	while(t--) Solve();
	return 0;
}