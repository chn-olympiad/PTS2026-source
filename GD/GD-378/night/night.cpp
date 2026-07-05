#include<cstdio>
#include<queue>
#include<vector>
using std::vector;
using std::deque;
const int N=256;
int c,t,n,m;
int a[N],b[N];
vector<int>way;
bool ok;
void dfs(deque<int>q,int sz){
	if(sz==m){
		bool flag=1;
		for(int i=1;i<=m;i++){
			if(q.front()==b[i]) q.pop_front();
			else{
				flag=0;
				break;
			}
		}
		if(flag){
			ok=1;
			puts("Yes");
			for(int i:way) printf("%d ",i);
			puts("");
			return;
		}
		return;
	}
	if(sz<2) return;
	int num1=q.front();
	q.pop_front();
	int num2=q.front();
	q.pop_front();
	way.push_back(1);
	q.push_back(num1^num2);
	dfs(q,sz-1);
	way.pop_back();
	
	if(ok) return;
	q.pop_back();
	q.push_front(num2);
	q.push_front(num1);
	
	num1=q.back();
	q.pop_back();
	num2=q.back();
	q.pop_back();
	way.push_back(2);
	q.push_front(num1^num2);
	dfs(q,sz-1);
	way.pop_back();
	return;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--){
		ok=0;
		way.clear();
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++) scanf("%d",&a[i]);
		for(int i=1;i<=m;i++) scanf("%d",&b[i]);
		deque<int>q;
		q.clear();
		for(int i=1;i<=n;i++) q.push_back(a[i]);
		dfs(q,n);
		if(!ok) puts("No");
	}
	return 0;
}
