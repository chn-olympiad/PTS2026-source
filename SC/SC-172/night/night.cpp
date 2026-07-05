#include<bits/stdc++.h>
using namespace std;
const int N=256,M=1e5+3;
int c,t,n,m,a[N],b[N],cnt;
bool ans[N];
struct Node{
	int len;
	unsigned long long a[2];
};
vector<Node>v[M];
bool work(int x,int l,int r){
	unsigned long long bb1=0,bb2=0;
	for(int i=l;i<r;i++)bb1=bb1*2027+a[i],bb2=bb2*3737+a[i];
	for(Node y:v[bb1%M]){
		if(y.len==r-l&&y.a[0]==bb1&&y.a[1]==bb2)return 0;
	}
	v[bb1%M].emplace_back(Node{r-l,bb1,bb2});
	if(x==n-m){
		for(int i=0;i<m;i++){
			if(a[l+i]!=b[i])return 0;
		}
		printf("Yes\n");
		for(int i=0;i<n-m;i++)printf("%d ",ans[i]+1);
		printf("\n");
		return 1;
	}
	bool f;
	int k;
	k=a[r],ans[x]=0,a[r]=a[l]^a[l+1],f=work(x+1,l+2,r+1),a[r]=k;
	if(f)return 1;
	k=a[l-1],ans[x]=1,a[l-1]=a[r-1]^a[r-2],f=work(x+1,l-1,r-2),a[l-1]=k;
	return f;
}
int main(){
	freopen("night.in","r",stdin),freopen("night.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--){
		scanf("%d%d",&n,&m);
		for(int i=0;i<n;i++)scanf("%d",&a[i]);
		for(int i=0;i<m;i++)scanf("%d",&b[i]);
		if(m==1){
			for(int i=0;i<n;i++)b[0]^=a[i];
			if(!b[0]){
				printf("Yes\n");
				for(int i=1;i<n;i++)printf("1 ");
				printf("\n");
			}
			else printf("No\n");
			continue;
		}
//		if(n-m<=25){
			for(int i=0;i<M;i++)v[i].clear();
			for(int i=n;i<(n<<1);i++)a[i]=a[i-n];
			if(!work(0,n,n<<1))printf("No\n");
//		}
	}
	return 0;
}