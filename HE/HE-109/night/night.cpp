#include<bits/stdc++.h>
using namespace std;
int c,t,n,m;
bool ff;
long long b[255];
int ans[255];
deque<long long> q;
void dfs(deque<long long> dui,int ans[],int len,int op){
	if(ff||len<m)return;
	if(len==m){
		bool fl=1;
		for(int i=1;i<=m;i++){
			long long aa=dui.front();
			dui.pop_front();
		//	cout<<aa<<' '<<b[i]<<'\n';
			if(aa!=b[i]){
				fl=0;
				break;
			}
		}
		if(fl){
			puts("Yes");
			for(int j=1;j<=op;j++){
				cout<<ans[j]<<' ';
			}
			putchar('\n');
			ff=1;
			return;
		}else{
			return;
		}
	}else{
		long long r=dui.front();
		dui.pop_front();
		long long w=dui.front();
		dui.pop_front();
		dui.push_back(r^w);
		ans[++op]=1;
		//cout<<op<<'\n';
		dfs(dui,ans,len-1,op);
		//cout<<' '<<len<<' '<<op<<'\n';
		op--;
		dui.pop_back();
		dui.push_front(w);
		dui.push_front(r);
		r=dui.back();
		dui.pop_back();
		w=dui.back();
		dui.pop_back();
		dui.push_front(r^w);
		ans[++op]=2;
		dfs(dui,ans,len-1,op);
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		while(!q.empty())q.pop_back();
		for(int i=1;i<=n;i++){
			long long xx;
			cin>>xx;
			q.push_back(xx);
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		ff=0;
		dfs(q,ans,n,0);
		if(!ff){
			puts("No");
		}
	}
	
	return 0;
} 
