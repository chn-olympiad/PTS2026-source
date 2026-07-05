#include<bits/stdc++.h>
using namespace std;
const int N=10000,inf=1e9;
int n,m,k,bj,a[N],b[N],t[N],f[N];
char s[N];
void dg(int x){
	if(bj)return ;
	if(x>m){
		int res=0;
		bool bk=0;
		for(int i=1;i<=m;i++){
			int bz=0;
			for(int j=i;j<=m;j++){
				if(bz){
					res++;
					continue;
				}
				if(j-i+1>n)break;
				if(b[j]<a[j-i+1])
				bz=1;
				if(bz){
					res++;
					continue;
				}
				if(b[j]>a[j-i+1])
				break;
				if(j-i+1<n)res++;
			}
			if(i+n-1<=m&&!bk){
				bool bt=0;
				for(int j=i;j<=i+n-1;j++){
					if(b[j]!=a[j-i+1]){
						bt=1;
						break;
					}
				}
				if(!bt)bk=1;
			}
		}
		if(res==k&&bk){
			bj=1;
			for(int i=1;i<=m;i++)
			t[i]=b[i];
			return ;
		}
		return ;
	}
	b[x]=0;
	dg(x+1);
	b[x]=1;
	dg(x+1);
}
int get(int x){
	if(x<n)return x*(x+1)/2;
	return (n-1)*n/2+(n-1)*(x-n+1);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,T;
	scanf("%d%d",&c,&T);
	while(T--){
		scanf("%d%d",&n,&k);
		int bz=0;
		scanf("%s",s+1);
		for(int i=1;i<=n;i++)
		a[i]=s[i]-'0',bz|=a[i];
		if(!bz){
			for(int i=0;i<=k;i++)
			f[i]=inf;
			for(int i=n;get(i)<=k;i++)
			f[get(i)]=0;
			for(int i=1;get(i)<=k;i++){
				int c=get(i);
				for(int x=0;x+c<=k;x++)
				f[x+c]=min(f[x+c],f[x]+1);
			}
			if(f[k]==inf){
				printf("Impossible\n");
				continue;
			}
			int cur=k;
			vector<int>ans;
			while(f[cur]>0){
				for(int i=1;get(i)<=cur;i++){
					int c=get(i);
					if(f[cur-c]==f[cur]-1){
						cur-=c;
						ans.push_back(i);
						break;
					}
				}
			}
			ans.push_back((cur-(n*(n-1)/2))/(n-1)+n-1);
			bool fl=0;
			for(int v:ans){
				if(fl)printf("1");
				for(int i=1;i<=v;i++)
				printf("0");
				fl=1;
			}
			printf("\n");
		}
		else{
			bj=0;
			for(m=1;m<=15;m++){
				dg(1);
				if(bj){
					for(int i=1;i<=m;i++)
					printf("%d",t[i]);
					printf("\n");
					break;
				}
			}
			if(!bj)printf("Impossible\n");
		}
	}
	return 0;
}
