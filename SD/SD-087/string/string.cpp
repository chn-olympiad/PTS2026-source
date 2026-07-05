#include<bits/stdc++.h>
#define ll long long
using namespace std;

inline int read(){
	int s=0,k=1;
	char c=getchar();
	while(c>'9'||c<'0'){
		if(c=='-') k=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		s=(s<<3)+(s<<1)+(c^48);
		c=getchar();
	}
	return s*k;
}

const int N=205,M=3005;
int n,K,ID;
char s[N];

namespace subtask1{
	int t[N],lim,fac[18];
	
	bool check(int len){
		int cnt=0,flg=0;
		for(int l=1;l<=len;l++){
			int sum=0;
			for(int r=l;r<=len;r++){
				if(r-l+1>n){
					if(sum<lim) cnt++;
				}
				else{
					int p=r-l+1;
					sum+=fac[n-p]*(t[r]+1);
					if(sum<lim) cnt++;
					if(sum==lim) flg=1;
				}
			}
		}
		return flg&&cnt==K;
	}
	
	void solve(){
		fac[0]=1;
		for(int i=1;i<18;i++) fac[i]=fac[i-1]*3;
		lim=0;
		for(int i=1;i<=n;i++) lim+=fac[n-i]*(s[i]-'0'+1);
		for(int len=1;len<=15;len++){
			for(int s=0;s<1<<len;s++){
				for(int i=0;i<len;i++)
					t[i+1]=s>>i&1;
				if(check(len)){
					for(int i=0;i<len;i++) putchar('0'+(s>>i&1));putchar('\n');
					return ;
				}
			}
		}
		printf("Impossible\n");
	}
}

namespace subtask2{
	const int inf=1e9+7;
	int fac[2005],f[2005][2005],pre[2005][2005];
	
	bool ok(){
		for(int i=1;i<=n;i++)
			if(s[i]!='0') return 0;
		return 1;
	}
	
	void solve(){
		fac[0]=0;
		for(int i=1;i<=K;i++) fac[i]=fac[i-1]+min(i,n-1);
		if(fac[n]>K){
			printf("Impossible\n");
			return ;
		}
		for(int i=0;i<=K;i++)
			for(int j=0;j<=K;j++) f[i][j]=inf;
		for(int i=n;i<=K&&fac[i]<=K;i++) f[0][fac[i]]=i;
		for(int i=0;i<K;i++)
			for(int j=0;j<=K;j++){
				if(f[i+1][j]>f[i][j]){
					f[i+1][j]=f[i][j];
					pre[i+1][j]=j;
				}
				if(j+fac[i+1]<=K&&f[i+1][j+fac[i+1]]>f[i][j]+i+2){
					f[i+1][j+fac[i+1]]=f[i][j]+i+2;
					pre[i+1][j+fac[i+1]]=j;
				}
			}
		int ans=inf,pos=-1;
		for(int i=0;i<=K;i++)
			if(f[i][K]<inf){
				if(f[i][K]<ans) ans=f[i][K],pos=i;
			}
//		cout<<ans<<endl;
		if(ans==inf) printf("Impossible\n");
		else{
//			int cnt=0;
			int x=pos,y=K;
			while(x>0){
				int z=pre[x][y];
				if(z==y){
					x--;
					continue;
				}
				for(int i=1;i<=x;i++) putchar('0');
				putchar('1');
//				cnt+=x+1;
				x--;y=z;
			}
			for(int i=n;i<=K&&fac[i]<=K;i++)
				if(fac[i]==y){
					for(int j=1;j<=i;j++) putchar('0');
//					cnt+=i;
					break;
				}
//			assert(cnt==ans);
			putchar('\n');
			return ;
		}
	}
}

void solve(){
	n=read();K=read();
	scanf("%s",s+1);
	if(ID<=3) subtask1::solve();
	else if(subtask2::ok()) subtask2::solve();
}

int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ID=read();int T=read();
	while(T--) solve();
	return 0;
}

