#include<bits/stdc++.h>
#define ll long ong
#define vi vector<int>
#define fr(i,a,b) for(int i=a;i<=b;i++)
#define rf(i,a,b) for(int i=a;i>=b;i--)
char Begin;
int read(){
	int num=0;
	char ch;ch=getchar();
	while(ch<48||ch>57)ch=getchar();
	while(ch>47&&ch<58){
		num=(num<<1)+(num<<3)+(ch^48);
		ch=getchar();
	}return num;
}
int Read(){
	char ch;ch=getchar();
	while(ch<48||ch>57)ch=getchar();
	return ch^48;
}
using namespace std;
const int N=3015;
int tid,n,m;
int a[N],A[N];
bool flag;
int s=0,S=0;
bool chk(int N){
	s=S=0;
	if(n==1&&a[1]+1==A[1])S++;
	fr(l,1,N)fr(r,l,N){
		if(A[r]>a[r-l+1])break;
		if(A[r]<a[r-l+1]){s+=N-r+1;break;}
		if(r-l+2==n&&r<N&&A[r+1]==a[n]+1)
			S++;
		s++;
	}
	if(s!=m||S==0)return 0;
	fr(i,1,N)putchar(A[i]^48);
	puts("");return 1;
}
namespace Subtask1{
	void dg(int x,int N){
		if(!x){flag=chk(N);return;}
		A[x]=0;dg(x-1,N);
		if(flag)return;
		A[x]=1;dg(x-1,N);
	}
	void work(){
		flag=0;
		fr(k,n,15){
			dg(k,k);
			if(flag)return;
		}puts("Impossible");
	}
}
namespace Subtask2{
	void dg(int x,int N){
		if(!x){flag=chk(N);return;}
		A[x]=0;dg(x-1,N);
		if(flag)return;
		A[x]=1;dg(x-1,N);
	}
	void work(){
		flag=0;
		fr(k,1,m){
			dg(k,k);
			if(flag)return;
		}puts("Impossible");
	}
}
namespace Subtask3{
	void work(){
		if(n==1){puts("Impossible");return;}
		int now=0;s=0;
		while(m){
			s=min(s+1,n-1);
			if(m>=s){
				putchar(48),m-=s;
			}else{
				putchar(49),s=0;
			}
		}putchar(10);
	}
}
void work(){
	n=read(),m=read();
	fr(i,1,n)A[i]=a[i]=Read();
	a[n]--;fr(i,n+1,3000)a[i]=2;
	if(chk(n))return;
	if(s>m){puts("Impossible");return;}
	if(tid<4)return Subtask1::work();
	if(tid<7)return Subtask3::work();
	Subtask2::work();
}
char End;
int main(){
	cerr<<(&End-&Begin)/1024/1024<<endl;
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	tid=read();int T=read();
	while(T--)work();
}