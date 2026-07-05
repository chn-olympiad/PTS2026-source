//GZ-023
//毕节梁才学校 罗悦辉  
#include<vector>
#include<iostream>
using namespace std;

/*
无奖竞猜：6道题我能不能上100分  

欢迎来到传统老项目：dfs!!!
作为一个体验选手，我们也是灰常的开心啊 
*/

int c,T;
int n,m;

int a[310];
int b[310]; 

vector<int> ans;

int q[710];
int tt=300,hh=301;
int d[710];
int bb=300,ff=301;

bool dfs(int u){
	if(u>n-m){
		
		tt=300,hh=301;
		bb=300,ff=301;
		for(int i=1;i<=n;i++) q[++tt]=a[i];
		for(int i=n;i>=1;i--) d[++bb]=a[i];
		
		for(int i=0;i<(int)ans.size();i++){
			if(ans[i]==1){
				int top1=q[hh++],top2=q[hh++];
				int top3=top1^top2;
				q[++tt]=top3;
				bb-=2;
				d[--ff]=top3;
			}else{
				int top1=d[ff++],top2=d[ff++];
				int top3=top1^top2;
				d[++bb]=top3;
				tt-=2;
				q[--hh]=top3;
			}
		}
		
		for(int i=1;i<=m;i++){
			if(q[hh++]!=b[i]) return true;
		}
		
		puts("Yes");
		for(int i=0;i<(int)ans.size();i++) printf("%d ",ans[i]);
		puts("");
		
		return false;
	}
	ans.push_back(1);
	if(!dfs(u+1)) return false;
	ans.pop_back();
	ans.push_back(2);
	if(!dfs(u+1)) return false;
	ans.pop_back();
	return true;
}

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	
	scanf("%d%d",&c,&T);
	for(int k=1;k<=T;k++){
		
		ans.clear();		
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++) scanf("%d",&a[i]);
		for(int i=1;i<=m;i++) scanf("%d",&b[i]);
		
		if(c<=2){
			//开搜！  
			if(dfs(1)) puts("No");
		}
		else if(c==3){
			int t=0;
			for(int i=1;i<=n;i++) t^=a[i];
			if(t!=b[1]) puts("No");
			else {
				puts("Yes");
				for(int i=1;i<=n-m;i++) cout<<1<<' ';
				puts("");
			}
		}
	}
	
	return 0;
}  
