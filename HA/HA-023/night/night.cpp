#include<bits/stdc++.h>
using namespace std;
#define intt long long
namespace IO{
	inline intt read(){
		intt x=0,f=1;char ch=getchar();
		for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
		for(;ch>='0'&&ch<='9';ch=getchar())x=(x<<3)+(x<<1)+ch-'0';
		return x*f;
	}
	inline void write(intt x){
		if(x<0)putchar('-'),x=-x;
		if(x>9)write(x/10);
		putchar(x%10+'0');return;
	}
	inline void print(intt x,bool fl){
		write(x);if(fl)putchar('\n');
		else putchar(' ');return;
	}
}using namespace IO;
namespace Code{
	#define For(i,a,b) for(int i=a;i<=b;i++)
	#define Rep(i,a,b) for(int i=a;i>=b;i--)
	#define mk make_pair
	#define pb push_back
	typedef pair<intt,intt>PII;
	typedef vector<intt>Vntt;
	const intt N=310;
	intt A[N],B[N],V[N],n,m,fl;
	inline void dfs(intt x,intt k){
		if(x==k+1){
			deque<intt>Q;
			For(i,1,n)Q.pb(A[i]);
			For(i,1,k){
				if(V[i]==1){
					intt ans=Q.front();Q.pop_front();
					ans^=Q.front();Q.pop_front();
					Q.pb(ans); 
				}
				else{
					intt ans=Q.back();Q.pop_back();
					ans^=Q.back();Q.pop_back();
					Q.push_front(ans); 
				}
			}
			For(i,1,m){
				if(Q.front()!=B[i]){
					return;
				}Q.pop_front();
			}
			puts("Yes");
			For(i,1,k)print(V[i],0);
			puts("");
			fl=1;return;
		}
		V[x]=1;dfs(x+1,k);
		V[x]=2;dfs(x+1,k);
		return;
	} 
	inline void main(){
		intt c=read(),T=read();
		while(T--){
			n=read();m=read();
			For(i,1,n)A[i]=read();
			For(i,1,m)B[i]=read();
			if(c==3){
				intt Ans=0;
				For(i,1,n)Ans^=A[i];
				if(Ans==B[1]){
					puts("Yes");
					For(i,2,n)print(1,i==n);
				}
				else{
					puts("No");
				} continue;
			}fl=0;
			dfs(1,n-m);
			if(!fl)puts("No"); 
		}
		return;
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	Code::main();return 0;
}

