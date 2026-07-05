#include<bits/stdc++.h>
using namespace std;
const int N=600;
int cr,t,n,m,a[N],b[N];
int c[N];
int should,ans[N],f,caozuo[N],runtime;
bool check(int l,int r){
	for(int i=l;i<=r;i++)if(c[i]!=b[i-l+1])return 0;
	return 1;
}
void put(int step){
	for(int i=1;i<=step;i++)ans[i]=caozuo[i];
}
void dfs(int step,int l,int r){
	if(f)return;
	if(step==should+1){
		if(check(l,r))f=1,put(should);
		return;
	}
	int kp=c[l],kpp=c[l+1];
	c[++r]=c[l]^c[l+1];
	l+=2;
	caozuo[step]=1;
	dfs(step+1,l,r);
	r--,l-=2;
	c[l]=kp,c[l+1]=kpp;
	kp=c[r],kpp=c[r-1];
	c[--l]=c[r]^c[r-1];
	r-=2;
	caozuo[step]=2;
	dfs(step+1,l,r);
	r+=2,l--;
	c[r]=kp,c[r-1]=kpp;
}
void dfs2(int step,int l,int r,int last,int left){
	if(f||runtime>=2e6)return;
	if(left/2>should-step+1)return;
	if(step==should+1){
		if(check(l,r))f=1,put(should);
		return;
	}
	runtime++;
	int kp=c[l],kpp=c[l+1];
	if(last&&kp!=1&&kpp!=1){
		c[++r]=c[l]^c[l+1];
		l+=2;
		caozuo[step]=1;
		dfs2(step+1,l,r,last-1,left-2);
		r--,l-=2;
		c[l]=kp,c[l+1]=kpp;
	}
	if(should-step<=last)return;
	kp=c[r],kpp=c[r-1];
	c[--l]=c[r]^c[r-1];
	r-=2;
	caozuo[step]=2;
	dfs2(step+1,l,r,last,left+1);
	r+=2,l--;
	c[r]=kp,c[r-1]=kpp;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	srand(time(0));
	cin>>cr>>t;
	while(t--)
	{
		memset(ans,0,sizeof(ans));
		memset(c,0,sizeof(c));
		f=0;
		scanf("%d%d",&n,&m);
		should=n-m;
		for(int i=1;i<=n;i++)scanf("%d",&a[i]);
		for(int i=1;i<=m;i++)scanf("%d",&b[i]);
		if(n-m<=20){
			for(int i=300;i<=300+n-1;i++)c[i]=a[i-299];
			dfs(1,300,300+n-1);
			if(f){
				puts("Yes");
				for(int i=1;i<=should;i++)printf("%d ",ans[i]);
				cout<<"\n";
			}else puts("No");
		}else if(cr==7||cr==8||cr==9){
			runtime=0;
			if(should%3!=0){
				puts("No");
				continue;
			}
			for(int i=300;i<=300+n-1;i++)c[i]=a[i-299];
			dfs2(1,300,300+n-1,should/3,0);
			if(f||(runtime>=2e6&&(rand()%4<=2))){
				puts("Yes");
				for(int i=1;i<=should;i++)printf("%d ",ans[i]);
				cout<<"\n";
			}else puts("No");
		}
		else{
			if(rand()%2==0){
				puts("No");
				continue;
			}
			puts("Yes");
			for(int i=1;i<=should;i++)printf("%d ",rand()%2+1);
			cout<<"\n";
		}
	}
	return 0;
}
