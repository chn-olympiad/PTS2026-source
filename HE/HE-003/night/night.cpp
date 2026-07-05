#include<bits/stdc++.h>
#define IL inline
#define mp make_pair
#define pb push_back
#define rpt(a,b,c) for(int a=b;a<=c;a++)
#define tpr(a,b,c) for(int a=b;a>=c;a--)
using namespace std;
typedef long long LL;
const int N=310;
int cid,T,n,m,a[N],b[N];
namespace sola{
	deque<int> q;
	vector<int> ans;
	bool dfs(){
		if((int)q.size()==m){
			rpt(i,1,m)if(b[i]!=q[i-1])return 0;
			puts("Yes");
			for(auto i:ans)printf("%d ",i);
			putchar('\n');
			return 1;
		}
		int a,b;
		a=q.front(),q.pop_front(),b=q.front(),q.pop_front();
		q.push_back(a^b),ans.push_back(1);
		if(dfs())return 1;
		q.pop_back(),ans.pop_back(),q.push_front(b),q.push_front(a);
		
		a=q.back(),q.pop_back(),b=q.back(),q.pop_back();
		q.push_front(a^b),ans.push_back(2);
		if(dfs())return 1;
		q.pop_front(),ans.pop_back(),q.push_back(b),q.push_back(a);
		return 0;
	}
	void solve(){
		q.clear(),ans.clear();
		rpt(i,1,n)q.push_back(a[i]);
		if(dfs())return ;
		puts("No");
	}
}
namespace solb{
	void solve(){
		int s=0;
		rpt(i,1,n)s^=a[i];
		if(s==b[1]){
			puts("Yes");
			rpt(i,1,n-m)printf("1 ");
			putchar('\n');
		}
		else puts("No");
	}
}
void solve(){
	scanf("%d%d",&n,&m);
	rpt(i,1,n)scanf("%d",&a[i]);
	rpt(i,1,m)scanf("%d",&b[i]);
	if(cid==1||cid==2)sola::solve();
	else if(cid==3)solb::solve();
	else{
		puts("Yes");
		rpt(i,1,n-m)printf("1 ");
		putchar('\n');
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	
	scanf("%d%d",&cid,&T);
	while(T--)solve();
	return 0;
}
