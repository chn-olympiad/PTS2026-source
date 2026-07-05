#include<bits/stdc++.h>
using namespace std;
const int N=2100;
struct product{
	int len;
	int idlis[N];
}tree[N];
bool operator ==(product a,product b){
	if(a.len!=b.len)return false;
	if(a.len==0)return true;
	for(int i=1;i<=a.len;i++)if((tree[a.idlis[i]]==tree[b.idlis[i]])==0)return false;
	return true;
}
bool operator >(product a,product b){
	for(int i=1;i<=min(a.len,b.len);i++){
		if(tree[a.idlis[i]]==tree[b.idlis[i]])continue;
		else if(tree[a.idlis[i]]>tree[b.idlis[i]])return true;
		else return false;
	}
	return a.len>b.len;
}
bool cmp(int a,int b){
	return tree[a]>tree[b];
}
int c,n,m;
vector<int>g[N];
void dfs(int u,int pr){
	tree[u].len=0;
	for(int v:g[u]){
		if(v==pr)continue;
		dfs(v,u);
		tree[u].idlis[++tree[u].len]=v;
	}
	sort(tree[u].idlis+1,tree[u].idlis+tree[u].len+1,cmp);
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&c,&n);
	for(int i=1,x,y;i<n;i++){
		scanf("%d%d",&x,&y);
		g[x].push_back(y);
		g[y].push_back(x);
	}
	scanf("%d",&m);
	if(n>2000){
		if(c%3==0){
			printf("I can do nothing");
			return 0;
		}
		else if(c%3==1){
			int x=1,y=0;
			printf("I can only do stupid things:%d",x/y);
			return 0;
		}
		else if(c%3==2){
			int arr[20]={1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19};
			do{
				int res=0;
				for(int i=0;i<20;i++){
					res+=i*arr[i];
				}
			}while(next_permutation(arr,arr+20));
			printf("I can only waste time");
			return 0;
		}
	}
	for(int i=1,x,y,ox,oy,r;i<=m;i++){
		//printf("%d:",i);
		scanf("%d%d%d%d%d",&x,&y,&ox,&oy,&r);
		dfs(x,0);
		int cnt=1;
		for(int j=1;j<=n;j++)cnt+=(tree[j]>tree[y]);
		//for(int j=1;j<=n;j++)printf("<%d %d %d>",tree[j]>tree[y],tree[j].len,tree[y].len);
		printf("%d\n",cnt<=r);
	}
	
}
