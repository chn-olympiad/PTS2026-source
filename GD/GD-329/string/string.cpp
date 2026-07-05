#include<bits/stdc++.h>
# define Maxn 205
using namespace std;
int c,T,n,k,s[Maxn];
int S[Maxn],d[Maxn],ans=1e9;
int p[Maxn],ptop;
char ch;
int check(int top) {
	int res=0;
	for(int i=1;i<=top;i++) {
		for(int j=i;j<=top;j++) {
			if(S[j]>s[j-i+1]) break;
			if(S[j]==s[j-i+1]) {
				if(j-i+1==n) break; 
				res++;continue;
			}
			res+=top-j+1;break;
		}
	}return res;
}
void clear() {
	for(int i=1;i<=n;i++) s[i]=0;
	ans=1e9;
}
void SolveA() {
	for(int len1=0;len1<=15-n;len1++) {
		for(int len2=0;len2<=15-n&&len1+len2<=15-n;len2++) {
			for(int s1=0;s1<(1<<len1);s1++) {
				for(int t=0;t<(1<<len2);t++) {
					int top=0;
					for(int i=len1-1;i>=0;i--) S[++top]=((s1>>i)&1);
					for(int i=1;i<=n;i++) S[++top]=s[i];
					for(int i=len2-1;i>=0;i--) S[++top]=((t>>i)&1);
//					if(top==2&&S[1]==1&&S[2]==0) printf("###%d\n",check(top));
					if(check(top)==k) {
							if(ans>n+len1+len2) {
								ans=n+len1+len2;
							ptop=top;
							for(int i=1;i<=top;i++)
							p[i]=S[i];
						}
					}
				}
			}
		}
	} 
	if(ans==1e9) printf("Impossible\n");
	else {
		for(int i=1;i<=ptop;i++) printf("%d",p[i]);
		printf("\n");
	}
	clear();
}
void SolveB() {
	int sum=0;
	for(int i=1;i<=n;i++) sum+=min(n-i+1,n-1);
	if(sum>k||n==1) printf("Impossible\n");
	else {
		ptop=0;
		while(k>=(n-1)) ptop++,k-=(n-1);
		ptop+=k;
		for(int i=1;i<=ptop;i++) printf("0");
		printf("\n");
	}clear();
}
void SolveC() {
	int sum=0;
	for(int i=1;i<=n;i++) sum+=min(n-i+1,n-1);
	if(sum>k||n==1) printf("Impossible\n");
	else {
		k-=sum;
		printf("%d\n",k);
		int X=1e9,Y=1e9;
		for(int y=0;y<=n;y++) {
			for(int x=0;;x++) {
				if(y*n+(n+x+n+1+y+y)*x/2>k) break;
				if(y*n+(n+x+n+1+y+y)*x/2==k) {
					if(X+Y>x+y) X=x,Y=y;
					break;
				}
			}
		}
		if(X==1e9) printf("Impossible\n");
		else {
			for(int i=1;i<=X;i++) printf("0");
			for(int i=1;i<=n;i++) printf("1");
			for(int i=1;i<=Y;i++) printf("0");
			printf("\n");
		}
	}clear();
}
int main() {
//	freopen("my.out","w",stdout);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--) {
		scanf("%d%d",&n,&k);
		for(int i=1;i<=n;i++)
			cin>>ch,s[i]=ch-'0';
		if(c==0||c==1||c==2||c==3) {SolveA();continue;}
		if(c==0||c==4||c==5||c==6) {SolveB();continue;}
		if(c==0||c==7||c==8||c==9) {SolveC();continue;}
	}
	return 0;
}
