#include<bits/stdc++.h>
#define fst first
#define snd second
using namespace std;
typedef long long ll;
ll R(){
    ll w=0,f=1;char c=getchar();
    while(c<'0'||c>'9'){if(c=='-') f=-f;c=getchar();}
    while(c>='0'&&c<='9'){w=w*10-'0'+c;c=getchar();}
    return w*f;
}
void W(ll x){
    if(x<0) putchar('-'),x=-x;
    if(x>9) W(x/10);
    putchar('0'+x%10);
}
int const N=200+10,M=2000+10,K=67;
struct node{

};
int nxt[N],c[N],n,k;
char s[N];
namespace sub1{
	int g[20][(1<<15)+10],h[20][(1<<15)+10];
	void solve(){
		for(int i=1;i<=15;i++){
			for(int t=0;t<(1<<i);t++){
				g[i][t]=g[i-1][t%(1<<(i-1))];
				h[i][t]=h[i-1][t%(1<<(i-1))];
				int flg=0;
				for(int j=0;j<i;j++){
					int len=min(i-j,n),o=1;
					for(int k=0;k<len;k++){
						int x=(t>>(j+k)&1),y=s[k+1]-'0';
						if(x<y){break;}
						else if(x>y){
							o=0;break;
						}
						if(k==len-1) h[i][t]|=(i-j)==n,o=(i-j)<n;
					}
					// if(i==2&&t==2) printf("j=%d o=%d\n",j,o);
					g[i][t]+=o;
				}
				// printf("i=%d t=%d lst=%d g=%d h=%d\n",i,t,t%(1<<(i-1)),g[i][t],h[i][t]);
				if(h[i][t]&&g[i][t]==k){
					for(int j=0;j<i;j++){
						printf("%d",(t>>j)&1);
					}
					printf("\n");
					return;
				}
			}
		}
		printf("Impossible\n");
	}
}
namespace sub2{
	void solve(){
		int sum=k-((n*(n+1)/2)-1);
		if(sum<0){
			printf("Impossible\n");
			return;
		}
		for(int i=1;i<=n;i++) printf("0");
		int now=n;
		while(sum){
			// printf("sum=%d now=%d\n",sum,now);
			if(sum<n-1){
				// printf("???\n");
				while(sum){
					putchar('1');
					// printf("==%d %d\n",sum,now);
					while(sum<now*(now+1)/2) now--;
					for(int i=1;i<=now;i++) putchar('0');
					sum-=now*(now+1)/2;
				}
			}
			else{
				putchar('0');sum-=n-1;
			}
		}
		printf("\n");
	}
}
int main(){
	 freopen("string.in","r",stdin);
	 freopen("string.out","w",stdout);
	int _id=R(),T=R();
	while(T--){
		n=R(),k=R();
		int f0=1,f1=1;
		scanf("%s",s+1);
		for(int i=1;i<=n;i++){
			f0&=(s[i]=='0');
			f1&=(s[i]=='1');
		}
		if(_id<=3){
			sub1::solve();
			continue;
		}
		if(f0){
			sub2::solve();
			continue;
		}
	}

    return 0;
}
/*
0 1
3 9
101
*/
