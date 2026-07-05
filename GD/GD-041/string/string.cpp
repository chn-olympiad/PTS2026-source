#include<bits/stdc++.h>
using namespace std;
//const int N=;
int c,T,n,k,m,f[2005],fr[2005];
bool a[20],b[20],FLA;
bool dfs(int h){
	if(h==0){
		bool fl=0;
		for(int i=0;i+n<=m;i++){
			bool flg=1;
			for(int j=1;j<=n;j++){
				if(a[j]!=b[j+i]){
					flg=0;
					break;
				}
			}
			if(flg){
				fl=1;
				break;
			}
		}
		if(!fl)return 0;
		int cnt=0;
		for(int i=1;i<=m;i++){
			int zt=0;
			for(int j=i;j<=m;j++){
				int len=j-i+1;
				if(len>n){
					if(zt==0)zt=2;
				}
				else{
					if(zt==0){
						if(a[len]<b[j])zt=2;
						if(a[len]>b[j])zt=1;
					}
				}
				cnt+=zt==1;
				if(zt==0&&len<n)cnt++;
			}
		}
		if(cnt==k){
			for(int i=1;i<=m;i++)
				cout<<b[i];
			cout<<endl;
			return 1;
		}
		return 0;
	}
	b[h]=0;
	if(dfs(h-1))return 1;
	b[h]=1;
	if(dfs(h-1))return 1;
	return 0;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	
	scanf("%d%d",&c,&T);
	while(T--){
		scanf("%d%d",&n,&k);
		for(int i=1;i<=n;i++){
			char x;cin>>x;
			a[i]=x=='1';
		}
		if(n==1&&(!a[1])){
			printf("Impossible\n");
			continue;
		}
		if(c>=1&&c<=3){
			FLA=0;
			for(int i=n;i<=15;i++){
				m=i;//cout<<i<<endl;
				if(dfs(i)){
					break;
					FLA=1;
				}
			}
			if(!FLA)printf("Impossible\n");
		}
		else if(c>=4&&c<=6){
			k-=(1+n)*n/2-1;
			if(k<0){
				printf("Impossible\n");
				continue;
			}
			memset(f,0x3f,sizeof f);
			f[0]=n;
			for(int i=1;i<=k;i++){
				for(int j=1;j<n;j++){
					int o=(1+j)*j/2;
					if(o>i)break;
					if(f[i-o]+j+1<f[i])
						f[i]=f[i-o]+j+1,fr[i]=j;
				}
			}
			for(int i=n-1;i<=k;i++){
				if(f[i-n+1]+1<f[i])
					f[i]=f[i-n+1]+1,fr[i]=-1;
			}
			int p=k;
			for(int i=1;i<=n;i++)
				printf("0");
			while(p){
				if(fr[p]==-1)printf("0"),p-=n-1;
				else{
					int x=fr[p];
					printf("1");
					for(int i=1;i<=x;i++)
						printf("0");
					p-=(1+x)*x/2;
				}
			}
			printf("\n");
		}
	}
	
	return 0;
} 
