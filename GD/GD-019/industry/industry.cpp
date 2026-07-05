#include<bits/stdc++.h>
using namespace std;
mt19937 rd(time(0));
const int N=2e5+5;
int n,q;
namespace sub1{
	int rt;
	int f(int x,int y,int r){
		if(x==y)return r>=1;
		if(x==rt)return r>=2; 
		if(y==rt)return r>=2;
		if(y!=rt)return n==2?r>=2:r>=3;
	}
	void I(vector<int>&X,int ox,int x,int y){
		if(ox){
			X.push_back(x);
			if(x!=y)X.push_back(y);
			if(x!=y&&x!=rt&&y!=rt)X.push_back(rt);
		}else X.push_back(x);
	}
	int d[N];
	void main(){
		scanf("%d",&n);
		for(int i=1,x,y;i<n;i++)scanf("%d%d",&x,&y),d[x]++,d[y]++;
		rt=0;
		for(int i=1;i<=n;i++)if(d[i]==n-1)rt=i;
		scanf("%d",&q);
		int x,y,ox,oy,r; 
		for(int i=1;i<=q;i++){
			scanf("%d%d%d%d%d",&x,&y,&ox,&oy,&r);
			vector<int> X,Y; 
			I(X,ox,x,y),I(Y,oy,y,x);
			int ans=0; 
			for(auto u:X)for(auto v:Y)ans+=f(u,v,r);//cout<<u<<" "<<v<<" "<<r<<" "<<f(u,v,r)<<endl; 
			printf("%d\n",ans);
		} 
	}
}
namespace sub2{
	void main(){
		for(int i=1,x,y;i<n;i++)scanf("%d%d",&x,&y);
		scanf("%d",&q);
		int x,y,ox,oy,r; 
		for(int i=1;i<=q;i++){
			scanf("%d%d%d%d%d",&x,&y,&ox,&oy,&r);
			vector<int> X,Y; 
			if(ox||oy)printf("1\n");
			else printf("%d\n",x==y);
		} 
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;
	scanf("%d",&c);
	if(c==1)
	sub1::main();
	else if(c==2)
	sub2::main(); 
	return 0;
}

