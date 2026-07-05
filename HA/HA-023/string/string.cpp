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
	const intt N=210,M=1e5+10;
	char S[N];
	intt A[N];
	string p[N*N];
	intt k,fl;string W;
	inline void dfs(intt x,intt n){
		if(fl)return;
		if(x==n+1){
			intt cnt=0;
			For(l,1,n){
				string res="";
				For(r,l,n){
					res=res+(char)(A[r]+'0');
					if(res<W)cnt++;
					else break;
				}
			}
			if(cnt==k){
				For(i,1,n)write(A[i]);
				puts("");fl=1;
			}
			return;	
		} 
		A[x]=0;dfs(x+1,n);
		A[x]=1;dfs(x+1,n);
		return;		
	}
	inline void main(){
		intt c=read(),T=read();
		while(T--){
			intt n=read();k=read();fl=0;
			scanf("%s",S+1);W=""; 
			For(i,1,n)W+=S[i];
			if(c>=4&&c<=6){
				if(k<n*(n+1)/2){
					puts("Impossible");
					continue;
				}
				intt cnt=n*(n+1)/2; 
				For(i,1,n)write(0);
				For(i,cnt,k){
					cout<<"10";
				}puts("");
				continue;
			}
			else{
				For(i,1,15)if(!fl)dfs(1,i);
				if(!fl)puts("Impossible");
			}
		}
		return;
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	Code::main();return 0;
}

