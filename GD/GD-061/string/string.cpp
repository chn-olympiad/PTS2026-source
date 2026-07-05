#include<bits/stdc++.h>
#define FL(i,a,b) for(int i=(a);i<=(b);i++)
#define FR(i,a,b) for(int i=(a);i>=(b);i--)
#define ll long long
#define ld long double
#define PII pair<int,int>
using namespace std;
const int MAXN = 2e2 + 10;

int n,K,ans;
int s[MAXN],t[MAXN],Ans[MAXN]; 

void dfs(int d){
	if(d>ans) return ;
	if(d>n){
		int len=d-1;
//		printf("len=%d\n",len);
//		FL(i,1,d-1) printf("%d",t[i]),assert(t[i]<=1&&t[i]>=0);
//		puts("");
		bool fg=0;
		FL(i,1,len-n+1){
			bool now=1;
			FL(j,1,n) now&=(s[j]==t[i+j-1]);
			if(now){
				fg=1;
				break;
			}
		}
		if(fg){
//			if(len==6){
//				printf("len=%d\n",len);
//				FL(i,1,len) printf("%d",t[i]),assert(t[i]<=1&&t[i]>=0);
//				puts("");	
//			}
//			printf("len=%d\n",len);
//			FL(i,1,len) printf("%d",t[i]),assert(t[i]<=1&&t[i]>=0);
//			puts("");
			int cnt=0;
			FL(l,1,len){
				bool fg=0;
				int p=1;
				FL(r,l,len){
					if(p<=n&&!fg&&t[r]>s[p]) break;
					fg|=(p<=n&&t[r]<s[p]);
					if(fg||(!fg&&(r-l+1<n))) cnt++;
					p++; 
				}
//				if(len==6) printf("l=%d,cnt=%d\n",l,cnt);
			}
//			if(len==6) printf("cnt=%d\n",cnt);
			if(cnt==K){
				ans=len;
				FL(i,1,ans) Ans[i]=t[i];
			}
		}
	}
	t[d]=0,dfs(d+1);
	t[d]=1,dfs(d+1);
}

int main(){
//	freopen("string1.in","r",stdin);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int ID,Num;
	scanf("%d%d",&ID,&Num);
//	if(ID>=1&&ID<=3){
		while(Num--){
			scanf("%d%d",&n,&K),ans=16;
			FL(i,1,n) scanf("%1d",&s[i]);
			dfs(1);
			if(ans>=16) puts("Impossible");
			else{
				FL(i,1,ans) printf("%d",Ans[i]);
				puts("");
			}
		}	
		return 0;
//	}
//	if(ID>=4&&ID<=6){
//		while(Num--){
//			scanf("%d%d",&n,&K);
//			FL(i,1,K){
//				if(i<n) num[i]=i*(i-1)/2;
//				else num[i]=(i+(i-n+2))*(n-1)/2;
//				if(num[i]>K) break;
//			}
//			memset(f,0x3f,sizeof(f));
//			f[0][0]=0;
//			FL(i,1,n){
//				if(num[i]>K) break;
//				FL(j,0,K-num[i])
//					FL(k,0,1)
//						if(f[j+num[i]][k|(i>n)]>f[j][k]+i+1)
//							f[j+num[i]][k|(i>n)]=f[j][k]+i+1,prv[j+num[i]][k|(i>n)]={j,k};
//			}
//			if(!f[K][1]) puts("Impossible");
//			else{
//				PII now={K,1};
//				top=0;
//				FR(i,n,1){
//					while(now.first-prv[now.first][now.second].first==num[i]){
//						FL(j,1,i) st[++top]=0;
//						st[++top]=1;
//					}
//					now=prv[now.first][now.second];
//				}
//				FL(i,top-1,1) printf("%d",st[i]);
//				puts("");
//			}
//		}	
//		return 0;
//	}
}
