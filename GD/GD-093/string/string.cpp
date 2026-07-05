#include<bits/stdc++.h>
#define fi first
#define se second
#define mkp make_pair
using namespace std;
int c,T,n,k;
string s;
const int N=205;
int skk[N],top,f[N][2];
pair<int,int> to[N][2];
void sol1(){
	int n=1;
	while(n<=15){
		for(int S=0;S<(1<<n);S++){
			int ok=0,cnt=0;
			for(int i=0;i<n;i++){
				string t="";
				for(int j=i;j<n;j++){
					t+=(char)(((S>>j)&1)+'0');
					if(t==s) ok=1;
					else if(t<s) cnt++;
				}
			}
			if(ok&&cnt==k){
				for(int i=0;i<n;i++) cout<<((S>>i)&1);
				puts("");
				return;
			}
		}	
		n++;
	}
	puts("Impossible");
}
int cl(int x){
	if(x<k) return x*(x+1)/2;
	return (2*x+1-k)*k/2;
}
void sol2(){
	top=0;
	memset(f,0x3f,sizeof f);
	f[0][0]=0;
	for(int i=1;i<=k;i++){
		to[i][0]=to[i][1]=mkp(-1,-1);
		for(int j=1;;j++){
			if(cl(j)>i) break;
			if(j<n&&f[i-cl(j)][0]+j+1<f[i][0]) f[i][0]=f[i-cl(j)][0]+j+1,to[i][0]=mkp(i-cl(j),0);
			else if(j>=n&&f[i-cl(j)][0]+j+1<f[i][1]) f[i][1]=f[i-cl(j)][0]+j+1,to[i][1]=mkp(i-cl(j),0);
			if(f[i-cl(j)][1]+j+1<f[i][1]) f[i][1]=f[i-cl(j)][1]+j+1,to[i][1]=mkp(i-cl(j),1);
		}
	}
	if(to[k][1].se==-1) puts("Impossible");
	else{
		int n1=k,n2=1,t1,t2;
		while(n1){
			t1=to[n1][n2].fi,t2=to[n1][n2].se;
			skk[++top]=f[n1][n2]-f[t1][t2];
			n1=t1,n2=t2;
		}
		for(int i=top;i>1;i--){
			for(int j=1;j<=skk[i];j++) printf("0");
			printf("1");
		}
		for(int j=1;j<=skk[1];j++) printf("0");
		printf("\n");
	}
}
void solve(){
	scanf("%d%d",&n,&k);
	cin>>s;
//	if(c==0) sol2();
	if(c<=3) sol1();
	else if(c<=6) sol2();
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--) solve();
	return 0;
}

