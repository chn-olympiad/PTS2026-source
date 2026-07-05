#include<bits/stdc++.h>
using namespace std;
int c,t,n,k,i,j,o,p,q;
int a[205];
int d[3000005],l;
long long f[3005],pre[3005],ans[3005],len;
char s[205];
int main(){
	freopen("string.in","r",stdin);
	//freopen("string.out","w",stdout);
	scanf("%d%d",&c,&t);
	if(1<=c&&c<=3){
		while(t--){
			scanf("%d%d",&n,&k);
			scanf("%s",s+1);
			int fl=0;
			for(i=n;i<=15;i++){
				for(j=0;j<(1<<i);j++){
					int val=j,l=0;
					while(val){
						if(val&1) a[++l]=1;
						else a[++l]=0;
						val>>=1;
					}
					while(l<i) a[++l]=0;
					for(o=1;o<=l/2;o++) swap(a[o],a[l-o+1]);
					int ans=0,ff=0;
					for(o=1;o<=l-n+1;o++){
						ff=1;
						for(p=o;p<=o+n-1;p++){
							if(a[p]!=(s[p-o+1]-'0')){
								ff=0;
								break;
							}
						}
						if(ff==1) break;
					}
					if(ff==0) continue;
					for(o=1;o<=l;o++){
						for(p=o;p<=l;p++){
							int flag=0;
							if(n>p-o+1) flag=1;
							for(q=o;q<=min(p,o+n-1);q++){
								if(s[q-o+1]=='1'&&a[q]==0){
									flag=1;
									break;
								}
								if(s[q-o+1]=='0'&&a[q]==1){
									flag=0;
									break;
								}
							}
							ans+=flag;
						}
					}
					if(ans==k){
						fl=1;
						for(int o=1;o<=l;o++){
							printf("%d",a[o]);
						}
						printf("\n");
						break;
					}
				}
				if(fl==1) break;
			}
			if(fl==0){
				printf("Impossible\n");
			}
		}
	}else{
		while(t--){
			scanf("%d%d",&n,&k);
			l=0;
			for(i=1;;i++){
				int l1=1,l2=min(n-1,i);
				d[++l]=((i-l1+1)+(i-l2+1))*(l2-l1+1)/2;
				if(d[i]>k) break;
			}
			memset(f,0,sizeof(f));
			memset(pre,0,sizeof(pre));
			f[0]=1;
			for(i=1;i<=l;i++){
				for(j=d[i];j<=k;j++){
					if(f[j-d[i]]==1){
						f[j]=1;
						pre[j]=i;
					}
				}
			}
			if(f[k]==0){
				printf("Impossible\n");
			}else{
				len=0;
				while(k){
					ans[++len]=pre[k];
					k=k-d[pre[k]];
				}
				for(i=1;i<=len;i++){
					for(j=1;j<=ans[i];j++){
						printf("0");
					}	
					if(i!=len) printf("1");
				}
				printf("\n");
			}
		}
	}
	return 0;
}
