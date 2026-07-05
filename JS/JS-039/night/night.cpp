#include<stdio.h>
#include<map>

using namespace std;

const int N=2005,K=800;

int c,T,n,m,k,sa,sb,l,r,a[N],b[N],o[N],q[N];
map<pair<int,int>,int> chr;

bool check(){
	for(int i=1;i<=m;i++)
		if(q[l+i-1]!=b[i]) return false;

	return true;
}

bool dfs(){
	if(r-l+1==m) return check();
	
	o[++k]=1;
	int x=q[l],y=q[l+1];
	l+=2,q[++r]=x^y;

	if(dfs()) return true;

	q[--l]=y;
	q[--l]=x;
	r--;

	o[k]=2;
	x=q[r],y=q[r-1];
	r-=2,q[--l]=x^y;

	if(dfs()) return true;

	q[++r]=y;
	q[++r]=x;
	l++,k--;
	return false;
}

signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);

	int i,v,e;
	scanf("%d%d",&c,&T);
	chr[{0,1}]=1;
	chr[{0,2}]=0;
	chr[{1,0}]=0;
	chr[{1,2}]=1;
	chr[{2,0}]=1;
	chr[{2,1}]=0;

	while(T--){
		scanf("%d%d",&n,&m);
		sa=sb=0;

		for(i=1;i<=n;i++){
			scanf("%d",&a[i]);
			sa^=a[i];
		}

		for(i=1;i<=m;i++){
			scanf("%d",&b[i]);
			sb^=b[i];
		}

		if(sa!=sb){
			puts("No");
			continue;
		}

		if(m==1){
			puts("Yes");

			for(i=2;i<=n;i++) printf("1 ");

			puts("");
		}else if(c<=2){
			l=K,r=K-1,k=0;

			for(i=1;i<=n;i++)
				q[++r]=a[i];
			
			if(dfs()){
				puts("Yes");

				for(i=1;i<=k;i++) printf("%d ",o[i]);

				puts("");
			}else puts("No");
		}else if(m==2){
			for(l=1;l<=n;l++)
				for(r=l,v=0;r<=n;r++){
					v^=a[r];

					if((r-l+1)%3==0||(v!=b[1]&&v!=b[2])) continue;

					if((l-1)%3==(n-r)%3) continue;

					e=chr[{(l-1)%3,(n-r)%3}];

					if((r-l+1)%3==1) e^=1;

					if(v==b[e+1]) goto found;
				}

			puts("No");
			continue;
			found:puts("Yes");

			for(i=1;i<=n-m;i++) printf("1 ");

			puts("");
		}else{
			puts("Yes");

			for(i=1;i<=n-m;i++) printf("1 ");

			puts("");
		}
	}

	return 0;
}