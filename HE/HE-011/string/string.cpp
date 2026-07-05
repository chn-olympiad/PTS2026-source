#include<bits/stdc++.h>
using namespace std;
int ID,T;

namespace S1 {
	
	const int N=30;
	int n,K;
	char s[N];
	int a[N],A[N];
	int ans,Ans[N];
	
	void chck(int len){
		int sum=0;
		for(int i=1;i<=len;i++){
			int x=0;
			for(int l=i,r=1;l<=len && r<=n;l++,r++){
				if(A[l]!=a[r]) break;
				x++; 
			}
			if(x==n) sum+=x-1;
			else sum+=x;
			if(x<n && i+x<=len && !A[i+x]) sum+=len-(i+x)+1;
		}
		if(sum!=K) return ;
		if(len<ans){
			ans=len;
			for(int i=1;i<=ans;i++) Ans[i]=A[i];
		}
	}
	
	void Solve(){
		ans=16;
		scanf("%d%d",&n,&K);
		scanf("%s",s+1);
		for(int i=1;i<=n;i++) a[i]=s[i]-'0';
		for(int l1=0;l1<=15-n;l1++){
			for(int l2=0;l2<=15-n-l1;l2++){
				if(l1+l2+n>ans) continue;
				for(int i=0;i<(1<<l1);i++){
					for(int j=0;j<(1<<l2);j++){
						int tot=0;
						for(int k=1,x=j;k<=l2;k++,x>>=1) A[++tot]=(x&1);
						for(int k=1;k<=n;k++) A[++tot]=a[k];
						for(int k=1,x=i;k<=l1;k++,x>>=1) A[++tot]=(x&1);
						chck(tot); 
					}
				}
			}
		}
		if(ans==16) printf("Impossible\n");
		else {
			for(int i=1;i<=ans;i++) cout<<Ans[i];
			cout<<endl;
		}
	} 
}

namespace S2 {
	
	const int N=2e3+10;
	const int INF=1e9;
	int n,K;
	char s[N];
	int W[N],f[N],pre[N];
	
	void Print(int x){
		for(int i=1;i<=pre[x];i++) printf("0");
		if(W[pre[x]]==x) return ;
		printf("1");
		Print(x-W[pre[x]]);
	}
	
	void Solve(){
		scanf("%d%d",&n,&K);
		scanf("%s",s+1);
		if(n==1){
			if(K) printf("Impossible\n");
			else printf("0\n");
			return ;
		}
		int up=0;
		for(int i=1;;i++){
			W[i]=0;
			for(int l=1;l<=i;l++){
				if(i-l+1<n) W[i]+=i-l+1;
				else W[i]+=n-1;
			}
			up=i;
			if(W[i]>K) break; 
		}
		for(int i=0;i<=K;i++) f[i]=INF;
		for(int i=n;i<=up;i++) f[W[i]]=i,pre[W[i]]=i;
		for(int i=0;i<=K;i++){
			for(int j=1;j<=up && W[j]<=i;j++){
				int val=f[i-W[j]]+j+1;
				if(val<f[i]){
					pre[i]=j; f[i]=val;
				}
			} 
		}
		if(f[K]>=INF){
			printf("Impossible\n");
			return ;
		}
		Print(K);
		printf("\n");
	}
}

namespace S3 {
	
	const int N=3e2+10,M=2e3+10;
	const int INF=1e9;
	int n,K,B;
	char s[N];
	int W[M];
	int f[N][M][2];
	int ans;
	
	void Print(int i,int j,int op){
		//cerr<<i<<" "<<j<<" "<<op<<" "<<f[i][j][op]<<endl;
		if(!i) return ;
		int pre=i-f[i][j][op]-1;
		int val=j-pre*min(f[i][j][op],n-1)-i-W[f[i][j][op]];
		printf("0");
		for(int k=1;k<=f[i][j][op];k++) printf("1");
		if(f[pre][val][1]!=-1) Print(pre,val,1);
		else Print(pre,val,0);
	}
	
	void Solve(){
		scanf("%d%d",&n,&K);
		scanf("%s",s+1);
		B=300;
		for(int i=1;i<=B;i++){
			W[i]=0;
			for(int l=1;l<=i;l++){
				if(i-l+1<n) W[i]+=i-l+1;
				else W[i]+=n-1;
			} 
		}
		for(int i=1;i<=B;i++){
			for(int j=0;j<=K;j++) f[i][j][0]=f[i][j][1]=-1;
		}
		for(int i=1;i<=B;i++){
			if(i+W[i-1]>K) continue;
			if(i-1>=n) f[i][i+W[i-1]][1]=i-1;
			else f[i][i+W[i-1]][0]=i-1;
		}
		for(int i=1;i<=B;i++){
			for(int j=0;j<=K;j++){
				for(int P=0;P<2;P++){
					if(f[i][j][P]==-1) continue;
					for(int k=0;k<=B-i;k++){
						int np=P;
						if(k>=n) np=1;
						int val=j+i*min(k,n-1)+i+k+1+W[k];
						if(val<=K && i+k+1<=B) f[i+k+1][val][np]=k;
					}	
				}
			}
		} 
		ans=INF;
		for(int i=1;i<=B;i++){
			if(f[i][K][1]!=-1) ans=min(ans,i);
			for(int j=0;j<=K;j++){
				for(int P=0;P<2;P++){
					if(f[i][j][P]==-1) continue;
					for(int k=0;k<=B-i;k++){
						int np=P;
						if(k>=n) np=1;
						int val=j+i*min(k,n-1)+W[k];
						if(np && val==K) ans=min(ans,i+k);
					}
				}
			}
		} 
		//cerr<<ans<<endl;
		//cerr<<"OK\n";
		for(int i=1;i<=B;i++){
			if(f[i][K][1]!=-1 && ans==i){
				Print(i,K,1);
				printf("\n");
				return ;
			}
			for(int j=0;j<=K;j++){
				for(int P=0;P<2;P++){
					if(f[i][j][P]==-1) continue;
					for(int k=0;k<=B-i;k++){
						int np=P;
						if(k>=n) np=1;
						int val=j+i*min(k,n-1)+W[k];
						if(val==K && i+k==ans && np){
							for(int p=1;p<=k;p++) printf("1");
							Print(i,j,P);
							printf("\n");
							return ;
						}
					}
				}
			}
		} 
		printf("Impossible\n");
	}
}

int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&ID,&T);
	while(T--){
		if(ID<=3) S1::Solve(); 
		else if(ID<=6) S2::Solve();
		else if(ID<=9) S3::Solve();
	}	
	//cerr<<clock()*1.0/CLOCKS_PER_SEC<<endl;
	return 0;
}
