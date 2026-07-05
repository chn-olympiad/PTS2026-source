#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
#define fi first
#define se second
#define pb emplace_back
int cid;
inline ll read(){ ll x; scanf("%lld",&x); return x;}

int n,m,a[255],b[255],c[755],l,r;

namespace sol0{
	void main(){
		for(int i=0;i<(1<<n-m);i++){
			for(int x=1;x<=n;x++) c[x+n-1]=a[x];
			l=n,r=2*n-1;

			for(int o=0;o<n-m;o++){
				if((i>>o)&1){
					c[--l]=c[r-1]^c[r];
					r-=2;
				}else{
					c[++r]=c[l]^c[l+1];
					l+=2;
				}
			}

			bool f=1;
			for(int i=1;i<=m;i++)
				f&=(b[i]==c[l+i-1]);
			if(f){
				puts("Yes");
				for(int o=0;o<n-m;o++)
					printf("%d ",((i>>o)&1)+1);
				puts("");
				return;
			}
		}
		puts("No");
	}
}
namespace sol1{
	void main(){
		int all=0;
		for(int i=1;i<=n;i++) all^=a[i];
		if(all==b[m]){
			puts("Yes");
			for(int i=1;i<=n-m;i++) printf("1 ");
			puts("");
		}else{
			puts("No");
		}
	}
}
namespace sol2{
	const int N = 250;
	bool dp[255][255][255][2], jc[255][255][255][2];

	int n;

	void init(){
		for(int s=2;s<=N;s++)
			for(int i=1;i<=s;i++){
				for(int j=1;i+j<=s;j++){
					int k=s-i-j;
					if(i==1 && j==1 && k==0){
						dp[i][j][k][0]=1;
						dp[i][j][k][1]=0;
						continue;
					}

					// go left

					for(auto o:{0,1}){
						if(i>=2){
							if(i>2){
								if(dp[i-2][j][k+1][o]){
									dp[i][j][k][o]=1;
									jc[i][j][k][o]=0;
								}
							}else{
								if(dp[j][k+1][0][o^1]){
									dp[i][j][k][o]=1;
									jc[i][j][k][o]=0;
								}
							}
						}

						if(k>=2){
							if(dp[i+1][j][k-2][o]){
								dp[i][j][k][o]=1;
								jc[i][j][k][o]=1;
							}
						}else if(!k && j>=2){
							if(dp[1][i][j-2][o^1]){
								dp[i][j][k][o]=1;
								jc[i][j][k][o]=1;
							}
						}
					}
				}
			}
	}
	void main(){
		n=read();

		int i=-1,j,k,o;
		for(int l=1;l<=n;l++){
			int cur=0;
			for(int r=l;r<=n;r++){
				cur^=a[r];
				if(l==1 && r==n) continue; 

				if(cur==b[1]){
					int ii,jj,kk,oo;
					if(l==1){
						ii=r, jj=n-r, kk=0, oo=0;
						cout<<ii<<" "<<jj<<" "<<kk<<" "<<oo<<endl;
						if(dp[ii][jj][kk][oo]){
							i=ii,j=jj,k=kk,o=oo;
							break;
						}
					}else{
						ii=l-1, jj=r-l+1, kk=n-r, oo=1;
						cout<<ii<<" "<<jj<<" "<<kk<<" "<<oo<<endl;
						if(dp[ii][jj][kk][oo]){
							i=ii,j=jj,k=kk,o=oo;
							break;
						}
					}
				}else if(cur==b[2]){
					int ii,jj,kk,oo;
					if(l==1){
						ii=r, jj=n-r, kk=0, oo=1;
						cout<<ii<<" "<<jj<<" "<<kk<<" "<<oo<<endl;
						if(dp[ii][jj][kk][oo]){
							i=ii,j=jj,k=kk,o=oo;
							break;
						}
					}else{
						ii=l-1, jj=r-l+1, kk=n-r, oo=0;
						cout<<ii<<" "<<jj<<" "<<kk<<" "<<oo<<endl;
						if(dp[ii][jj][kk][oo]){
							i=ii,j=jj,k=kk,o=oo;
							break;
						}
					}
				}
				if(~i) break;
			}
			if(~i) break;
		}
		if(~i){
			puts("Yes");
			// while(i+j+k>2){
			// 	int now=(int)jc[i][j][k][o]+1;
			// 	printf("%d ",now);
			// 	if(now==1){
			// 		if(i>=2) i-=2, k++;
			// 		else if(i==2) i=j,j=k+1,k=0,o^=1;
			// 		else assert(0);
			// 	}else{
			// 		if(k>=2) i++, k-=2;
			// 		else if(!k && j>=2) k=j-2,j=i,i=1,o^=1;
			// 		else assert(0);
			// 	}
			// }
		}else{
			puts("No");
		}
	}
}
void procedure(){
	n=read(),m=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=m;i++) b[i]=read();

	// if(m==1){
	// 	sol1::main();
	// }else if(m==2){
	// 	sol2::main();
	// }else{
		if(cid<=2){
			sol0::main();
		}
	// }
}
int main(){
	assert(freopen("night2.ans","r",stdin));
	assert(freopen("tmp.ans","w",stdout));
	string s;
	while(cin>>s){
		if(s[0]=='Y' || s[0]=='N') cout<<s<<endl;
	}
}