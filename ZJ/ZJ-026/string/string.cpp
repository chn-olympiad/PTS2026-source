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


const int N = 2200, M = 710;
bitset<2005>f[N+5][M+5][2];
vector<tuple<int,int,int,int>>tr[N+5][M+5][2];

int calc(int i,int a,int b){
	if(x==0){
		return min({i,a,n-1});
	}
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
		f[0][code(0,0)][0][0]=1;
		int len=-1,aa,bb;

		int till=0;
		for(int i=1;i<=N;i++){
			for(int A=0;A<=n-x+1;A++)
				for(int B=0;B<=x;B++) for(auto o:{0,1}){
					int cur=code(A,B);
					if(!f[i-1][cur][o].count()){
						continue;
					}

					// cout<<"here "<<i<<" "<<A<<" "<<B<<" "<<o<<endl;

					{
						int a=min(n-x+1,A+1), b=B;
						// assert(a<=n-x+1 && b<=x);

						int cnt=calc(i,a,b);

						int cur2=code(a,b), o2=o|(a==n-x && b==x);
						f[i][cur2][o2]|=(f[i-1][cur][o]<<cnt);
						tr[i][cur2][o2].pb(0,cur,o,cnt);
						// cout<<"from "<<i-1<<" "<<A<<" "<<B<<" "<<o<<" go0 to "<<a<<" "<<b<<" "<<o2<<" cnt="<<cnt<<endl;
					}
					if(!A){
						int a=0, b=min(x,B+1);
						// assert(a<=n-x+1 && b<=x);

						int cnt=calc(i,a,b);

						int cur2=code(a,b), o2=o|(a==n-x && b==x);
						f[i][cur2][o2]|=(f[i-1][cur][o]<<cnt);
						tr[i][cur2][o2].pb(1,cur,o,cnt);
						// cout<<"from "<<i-1<<" "<<A<<" "<<B<<" "<<o<<" go1 to "<<a<<" "<<b<<" "<<o2<<" cnt="<<cnt<<endl;
					}else{
						int a=0, b=min(x,1);
						int cnt=calc(i,a,b);
						// assert(a<=n-x+1 && b<=x);

						int cur2=code(a,b), o2=o|(a==n-x && b==x);
						f[i][cur2][o2]|=(f[i-1][cur][o]<<cnt);
						tr[i][cur2][o2].pb(1,cur,o,cnt);
						// cout<<"from "<<i-1<<" "<<A<<" "<<B<<" "<<o<<" go1 to "<<a<<" "<<b<<" "<<o2<<" cnt="<<cnt<<endl;
					}
				}
			for(int A=0;A<=n-x+1;A++)
				for(int B=0;B<=x;B++){
					if(f[i][code(A,B)][1][k]) {
						len=i,aa=A,bb=B;
						break;
					}
				}
			till=i;
			// cerr<<i<<endl;
			if(~len) break;
		}
		// cerr<<"break"<<endl;
		if(~len){
			// printf("%d\n", len);
			int cur=code(aa,bb), o=1, res=k;
			vector<int>ans;

			// cout<<"first "<<a<<" "<<b<<endl;
			while(len){
				// cout<<"here "<<len<<" "<<decode(cur).fi<<","<<decode(cur).se<<" "<<o<<" "<<res<<endl;
				
				bool flg=0;
				for(auto [ch,sta,oo,val]: tr[len][cur][o]){

					if(res >= val && f[len-1][sta][oo][res-val]) {
						// cout<<"find "<<ch<<endl;
						
						ans.pb(ch);
						res-=val;
						cur=sta; o=oo;
						len--;
						flg=1;
						break;
					}
				}
				// assert(flg);
			}
			// reverse(ans.begin(), ans.end());
			for(auto x: ans) putchar('0'+x); puts("");

			// bool flg=0; int cnt=0;
			// for(int x=0;x<ans.size();x++){
			// 	int sb=0;
			// 	for(int y=x,z=0;y<ans.size();y++,z++){
			// 		int ch=ans[y];
			// 		if(!sb){
			// 			if(z<n){
			// 				if(s[z]-'0'!=ch) sb=(s[z]-'0'<ch)?-1:1;
			// 			}else sb=-1;
			// 		}
			// 		cnt+=(sb==1 || (sb==0 && z<n-1));
			// 		if(sb==0 && z==n-1) flg=1;
			// 	}
			// }	
			// cout<<"cnt="<<cnt<<" flg="<<flg<<endl;
			// assert(cnt==k && flg==1);
		}else{
			puts("Impossible");
		}
		for(int i=0;i<=till;i++)
			for(int j=0;j<=M;j++){
				f[i][j][0].reset(), f[i][j][1].reset();
				tr[i][j][0].clear(), tr[i][j][1].clear();
			}
	}
}
void procedure(){
	n=read(),k=read();
	scanf("%s",s);

	if(cid<=3){
		sol1::main();
	}else{
		x=0;
		for(int i=0;i<n;i++){
			if(s[i]=='1'){
				x=n-i;
				break;
			}
		}
		sol2::main();
	}
}
int main(){
	assert(freopen("string.in","r",stdin));
	assert(freopen("string.out","w",stdout));
	cid=read(); int T=read();
	while(T--) procedure();
}