#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
#define fi first
#define se second
#define pb emplace_back
int cid;
inline ll read(){ ll x; scanf("%lld",&x); return x;}


int n,k,x;
char s[205];

namespace sol1{
	void main(){
		for(int l=1;l<=15;l++){
			for(int t=0;t<(1<<l);t++){
				bool flg=0; int cnt=0;
				for(int x=0;x<l;x++){
					int sb=0;
					for(int y=x,z=0;y<l;y++,z++){
						int ch=((t>>y)&1);
						if(!sb){
							if(z<n){
								if(s[z]-'0'!=ch) sb=(s[z]-'0'<ch)?-1:1;
							}else sb=-1;
						}
						cnt+=(sb==1 || (sb==0 && z<n-1));
						if(sb==0 && z==n-1) flg=1;
					}
				}	
				// if(l==4 && t==10){
				// 	cout<<cnt<<","<<flg<<endl;
				// }			
				if(cnt==k && flg){
					for(int i=0;i<l;i++) putchar('0'+((t>>i)&1));
					puts("");
					return;
				} 
			}
		}
		puts("Impossible");
	}
}
int code(int a,int b){ return a*(x+1)+b; }
pair<int,int> decode(int a){ return {a/(x+1), a%(x+1)}; }
bitset<2000>f[2005][710][2];
vector<tuple<int,int,int,int>>tr[2005][710][2];

int calc(int i,int a,int b){
	int cnt;
	if(a==n-x){
		if(b<x) cnt=i;
		else cnt=n-1;
	}else if(a<n-x){
		cnt=a;
	}else cnt=i;
	return cnt;
}
namespace sol2{
	void main(){
		for(int i=0;i<=k;i++)
			for(int a=0;a<=n-x+1;a++)
				for(int b=0;b<=x;b++){
					f[i][code(a,b)][0].reset(), f[i][code(a,b)][1].reset();
					tr[i][code(a,b)][0].clear(), tr[i][code(a,b)][1].clear();
				}
		f[0][code(0,0)][0][0]=1;

		int len=-1,a,b;
		for(int i=1;i<=k;i++){
			for(int A=0;A<=n-x+1;A++)
				for(int B=0;B<=x;B++) for(auto o:{0,1}){
					int cur=code(A,B);

					{
						int a=min(n-x+1,A+1), b=B;
						int cnt=calc(i,a,b);
						f[i][code(a,b)][o|(a==n-x && b==x)]|=(f[i-1][cur][o]<<cnt);
						tr[i][code(a,b)][o|(a==n-x && b==x)].pb(0,cur,o,cnt);
					}
					if(!a){
						int a=0, b=min(x,B+1);
						int cnt=calc(i,a,b);
						f[i][code(a,b)][o|(a==n-x && b==x)]|=(f[i-1][cur][o]<<cnt);
						tr[i][code(a,b)][o|(a==n-x && b==x)].pb(0,cur,o,cnt);
					}else{
						int a=0, b=1;
						int cnt=calc(i,a,b);
						f[i][code(a,b)][o|(a==n-x && b==x)]|=(f[i-1][cur][o]<<cnt);
						tr[i][code(a,b)][o|(a==n-x && b==x)].pb(0,cur,o,cnt);
					}
				}
			for(int A=0;A<=n-x+1;A++)
				for(int B=0;B<=x;B++){
					if(f[i][code(A,B)][1][k]) {
						len=i,a=A,b=B;
						break;
					}
				}
			if(~len) break;
		}
		if(~len){
			printf("%d\n", len);
		}else{
			puts("Impossible");
		}
	}
}
void procedure(){
	n=read(),k=read();
	scanf("%s",s);
	sol1::main();
}
int main(){
	assert(freopen("string.in","r",stdin));
	assert(freopen("string.out","w",stdout));
	cid=read(); int T=read();
	while(T--) procedure();
}